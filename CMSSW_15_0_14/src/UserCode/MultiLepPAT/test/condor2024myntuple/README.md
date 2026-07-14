# Condor 批处理作业：J/psi + Z 四缪子分析（myntuple）

本项目是基于 HTCondor 的批处理框架，用于分析 CMS 四缪子（4mu）事例中的 J/psi + Z 通道（`mychannel = 89`）。程序读取来自 miniAOD 的 ntuple（TTree 路径：`mkcands/X_data`），输出 ROOT 直方图文件以及文本格式的事例列表。

---

## 目录结构

```
.
├── RAWcondor/                        # 作业生成所用的模板文件
│   ├── SplitAndRun.sh                # 将输入 ROOT 文件分组并提交 Condor 作业
│   ├── Run.sh                        # 在 worker 节点上执行的包装脚本
│   ├── runOnCondor                   # HTCondor submit 文件模板
│   └── runJobs.C                     # ROOT 宏模板（chain->Add + Loop 调用）
├── myntuple.h                        # TTree 头文件（由 ROOT MakeClass 自动生成）
├── myntuple.C                        # 主分析代码（包含选择判选、直方图填充）
├── myntuple_C.so                     # 编译后的共享库
├── myntuple_C.d                      # 依赖文件
├── myntuple.C.rootmap                # ROOT 映射文件
├── myntuple_C_ACLiC_dict_rdict.pcm   # PCM 字典
├── filelist.txt                      # 全部输入 ROOT 文件的绝对路径列表（一行一个）
├── filelists/                        # generateFolder.sh 按 (ERA, Muon) 拆分的子列表
├── jobdirs.txt                       # 作业目录名列表（由 generateFolder.sh 生成）
├── generateFolder.sh                 # 从 filelist.txt 生成作业目录
├── submit.sh                         # 循环进入各目录并提交所有作业
├── combine.sh                        # 用 hadd/cat 合并输出的 ROOT 文件和文本文件
├── cleanup.sh                        # 一键删除 generateFolder.sh 所生成的目录
└── filecombined/                     # 合并结果的输出目录（由 combine.sh 写入）
```

---

## 运行流程

### 第零步：编译分析库

在主目录下启动 ROOT，编译 `myntuple.C`：

```bash
root -b -q -l 'myntuple.C++'
```

生成 `myntuple_C.so` 等库文件后，后续 Condor 作业将通过 `Transfer_Input_Files` 把这些文件传至 worker 节点。

### 第一步：准备 filelist.txt 并生成作业目录

将待处理的 ROOT 文件绝对路径写入项目根目录的 `filelist.txt`（一行一个），然后：

```bash
bash generateFolder.sh
```

- 自动识别 `(ERA, Muon)` 类别（当前共 16 类，如 `2024B_PromptReco-v1` + `Muon0`）
- 在 `filelists/` 下写出各类别的过滤子列表
- 创建作业目录 `<ERA>_<Muon>/`（如 `2024B_PromptReco-v1_Muon0/`）
- 将 `RAWcondor/` 模板复制进各目录，并把 `SplitAndRun.sh` 中的 `FILELISTPATH` 替换为对应子列表
- 写入 `jobdirs.txt` 供后续脚本使用

### 第二步：提交作业

```bash
bash submit.sh
```

- 依次进入 `jobdirs.txt` 中的每个作业目录，执行 `SplitAndRun.sh`，该脚本将：
  1. 从 `filelists/<ERA>_<Muon>.txt` 读取 ROOT 文件路径
  2. 以 20 个文件为一组分批次生成 `runJobs_N.C` 宏
  3. 为每批次生成 `Run_N.sh` 和 `runOnCondor_N` submit 文件，并调用 `condor_submit` 提交
- 每个目录的提交日志写入上级目录的 `log_<jobDir>` 文件

### 第三步：合并输出

```bash
bash combine.sh
```

- 使用 `cat` 拼接各目录的文本输出至 `filecombined/signal1_<jobDir>.txt` 和 `signal2_<jobDir>.txt`
- 最终汇总为 `filecombined/signal1_ALL.txt` 与 `signal2_ALL.txt`

### 清除作业目录

```bash
bash cleanup.sh             # 交互确认后删除
bash cleanup.sh --dry-run   # 仅列出待删除目录，不实际执行
bash cleanup.sh --force     # 跳过确认直接删除
```

> **注意**：`cleanup.sh` 读取 `jobdirs.txt` 确定待删除目录；`filelists/` 与 `jobdirs.txt` 会保留。

---

## 分析参数说明

| 参数 | 值 | 说明 |
|---|---|---|
| `mychannel` | `89` | 分析通道：J/psi + Z |
| `myordermode` | `6` | 四缪子组合排序模式（基于质量卡方最小化） |
| `DIMUON_EBE_SCALE` | `1.16` | 逐事例质量误差缩放因子 |
| `DIMUON_WINDOW_NSIGMA_Z` | `3.0` | Z 质量窗口宽度（单位：sigma） |
| `DIMUON_WINDOW_NSIGMA_JPSI` | `3.0` | J/psi 质量窗口宽度（单位：sigma） |
| `BLIND_SIGNAL` | `false` | 信号盲化开关 |

### 主要判选条件

- 四缪子顶点拟合概率 `VtxCL >= 0.001`
- 触发器：`HLT_Dimuon0_Jpsi_Muon` 或 `HLT_Dimuon0_Jpsi3p5_Muon2`
- 所有缪子 `|eta| < 2.4`，总电荷 = 0
- 双缪子顶点概率 `>= 0.005`
- 双缪子 Z 质量窗口：逐事例 sigma × 3.0 × 1.16
- 双缪子 J/psi 质量窗口：逐事例 sigma × 3.0 × 1.16
- J/psi 对 pT 要求：两缪子均 >= 2.5 GeV；Z 对合并 pT >= 5 GeV

---

## 输入数据路径

数据路径由根目录的 `filelist.txt` 指定（一行一个绝对路径）。典型 EOS 层级结构：

```
/eos/user/h/hwen/miniAOD_hwen/MINI2024/
└── <ERA>/                              # 如 2024B_PromptReco-v1, 2024C_MINIv6NANOv15-v1
    └── <Muon>/                         # Muon0 或 Muon1
        └── <Muon>/
            └── RUN3MINI_<ERA>_<Muon>/
                └── <timestamp>/
                    └── 000N/
                        └── mymultilep_*.root
```

更新数据时，只需重新生成 `filelist.txt` 并再次运行 `bash generateFolder.sh`。

TTree 路径：`mkcands/X_data`

---

## 配置不同数据纪元

处理新数据时，通常只需：

| 文件 | 需修改的内容 |
|---|---|
| `filelist.txt` | 写入新的 ROOT 文件绝对路径列表 |
| `myntuple.C` | `mychannel`、质量常数、判选条件（若分析逻辑变化） |
| `myntuple.h` | 若 ntuple 分支结构变化，需用新样本重新 MakeClass |

`submit.sh`、`combine.sh`、`cleanup.sh` 均从 `jobdirs.txt` 读取作业目录，无需手动维护 Year/Mass 数组。

---

## 运行环境

Worker 节点通过 CVMFS 初始化 CMSSW 环境：

- **CMSSW 版本**：`CMSSW_15_0_14`
- **平台**：`el9_amd64_gcc12`
- **CMSSW 项目目录**：由 `mktemp -d` 在 `_CONDOR_SCRATCH_DIR` **之外**创建，作业结束后自动清理，避免 HTCondor 将 ~1 GB 的 CMSSW 目录回传至提交节点

### Condor 资源申请（`runOnCondor` 模板）

| 参数 | 值 |
|---|---|
| `request_memory` | `2000 MB` |
| `request_disk` | `5000 MB` |
| `request_cpus` | `1` |
| `Transfer_Output_Files` | `output_*`（只回传分析产出，不含 CMSSW） |

---

## 已知问题与修复记录

| 状态 | 文件 | 问题描述 |
|---|---|---|
| **已修复** | `generateFolder.sh` | 外层循环上限硬编码为 7，与 `Year` 数组实际长度不符；已改为 `${#Year[@]}` |
| **已修复** | `generateFolder.sh` | `clean.sh` 追加逻辑未遍历 `Year` 数组，已修正 |
| **已修复** | `submit.sh` / `combine.sh` | 循环上限同上，已统一修正 |
| **已修复** | `submit.sh` | 进入目录失败时缺少错误处理；已加 `cd … \|\| exit` 保护 |
| **已修复** | `RAWcondor/SplitAndRun.sh` | 使用旧式反引号语法及 `let`；已改为 `$()` 和 `(( ))` |
| **已修复** | `RAWcondor/SplitAndRun.sh` | `ls` 无法穿透时间戳/块子目录；已改为 `find … \| mapfile` |
| **已修复** | `RAWcondor/SplitAndRun.sh` | 跨存储软链接路径在 worker 节点不可达；已用 `readlink -f` 预解析 |
| **已修复** | `RAWcondor/Run.sh` | CMSSW 项目建在 `_CONDOR_SCRATCH_DIR` 导致 ~1 GB 回传；已改用 `mktemp -d` 并事后清理 |
| **已修复** | `RAWcondor/Run.sh` | `eval \`scramv1 project…\`` 语法错误（`scramv1 project` 无输出）；已移除 `eval` |
| **已修复** | `RAWcondor/Run.sh` | CMSSW 版本为 `CMSSW_14_1_4_patch3`，平台为 `slc7_amd64_gcc12`；已更新至 `CMSSW_15_0_14` / `el9_amd64_gcc12` |
| **已修复** | `RAWcondor/runOnCondor` | 缺少 `Transfer_Output_Files`、内存/磁盘/CPU 资源申请；已补充 |
| **已修复** | `RAWcondor/runJobs.C` | `gSystem->Load("myntuple_C.so")` 缺少 `./` 前缀，路径解析可能失败；已修正 |
| **已修复** | `myntuple.C` L1128 | J/psi 对质量判断中误用 Y(1S) 质量常数 `9.46`；已改为 `JPSI_MASS` |
| **已修复** | `myntuple.C` | `mycutforjson` 初始化为 `true` 且从不置 `false`，导致 lumi 认证判选完全失效；已改为初始化 `false` |
| **已修复** | `myntuple.C` | `TrigThreeMuonJpsi3p5mu2` 全局 `const bool` 声明被事例循环内同名变量遮蔽；已移除冗余声明 |
| **已修复** | `myntuple.C` | `float`/`double` 版本辅助函数大量重复；已用 `template <typename T>` 统一实现 |
| **已修复** | `myntuple.C` | 手动 `swap_*` 函数；已替换为标准 `std::swap` |
| **已修复** | `myntuple.C` | JSON 读取使用 `while (!eof())` 反模式；已改为 `while (infile >> tok)` |
| **已修复** | `myntuple.C` | `TFile` 仅 `new` 未 `Close/delete`；已在 `Loop()` 末尾补充资源释放 |
| **已修复** | `myntuple.C` | 声明但从未使用的变量 `multiCandNum`、`validCandNum`；已删除 |
| **待确认** | `runOnCondor` | `Transfer_Input_Files` 中未包含 JSON lumi 认证文件；若重新启用 `mycutforjson`，需将 JSON 文件加入传输列表并更新路径 |
