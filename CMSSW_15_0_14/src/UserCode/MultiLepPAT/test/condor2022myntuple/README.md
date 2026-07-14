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
├── generateFolder.sh                 # 按数据纪元/质量区间生成作业目录
├── submit.sh                         # 循环进入各目录并提交所有作业
├── combine.sh                        # 用 hadd/cat 合并输出的 ROOT 文件和文本文件
├── cleanup.sh                        # 一键删除 generateFolder.sh 所生成的目录
└── result/                           # 合并结果的输出目录（由 combine.sh 写入）
```

---

## 运行流程

### 第零步：编译分析库

在主目录下启动 ROOT，编译 `myntuple.C`：

```bash
root -b -q -l 'myntuple.C++'
```

生成 `myntuple_C.so` 等库文件后，后续 Condor 作业将通过 `Transfer_Input_Files` 把这些文件传至 worker 节点。

### 第一步：生成作业目录

```bash
bash generateFolder.sh
```

- 根据 `Year` 数组（共 10 个 2024 纪元）与质量区间编号（`Mass0`~`Mass7`）创建目录，例如 `2024GM0/`
- 将 `RAWcondor/` 中的模板文件复制进各目录，并通过 `sed` 依次替换三个占位符：

  | 占位符     | 替换为          | 说明                                |
  |-----------|-----------------|-------------------------------------|
  | `MASSNUM` | `j`（纯数字）    | `ParkingDoubleMuonLowMass<j>` 目录名 |
  | `MASS`    | `Mass<j>`       | `RUN3MINI_<YEAR>Mass<j>` 目录名      |
  | `YEAR`    | 年份字符串       | `Prompt2024/YEAR/` 路径段            |

  > **注意**：`MASSNUM` 的替换必须先于 `MASS`，因为前者包含后者作为子串。

### 第二步：提交作业

```bash
bash submit.sh
```

- 依次进入每个作业目录，执行 `SplitAndRun.sh`，该脚本将：
  1. 将 `MASSDIR` 路径中的跨存储软链接解析为真实物理路径（`readlink -f`）
  2. 用 `find` 递归收集所有 `mymultilep_*.root` 文件（穿透时间戳目录和块子目录）
  3. 以 20 个文件为一组分批次生成 `runJobs_N.C` 宏
  4. 为每批次生成 `Run_N.sh` 和 `runOnCondor_N` submit 文件，并调用 `condor_submit` 提交
- 每个目录的提交日志写入上级目录的 `log_<jobDir>` 文件

### 第三步：合并输出

```bash
bash combine.sh
```

- 使用 `hadd` 将各批次的 ROOT 直方图文件合并至 `../filecombined/myhbk_<jobDir>.root`
- 使用 `cat` 拼接文本输出文件至 `../filecombined/mydata_<jobDir>.txt`

### 清除作业目录

```bash
bash cleanup.sh             # 交互确认后删除
bash cleanup.sh --dry-run   # 仅列出待删除目录，不实际执行
bash cleanup.sh --force     # 跳过确认直接删除
```

> **注意**：`cleanup.sh` 内部的 `Year` 数组和 `NMASS` 变量需与 `generateFolder.sh` 保持一致。

---

## 分析参数说明

| 参数 | 值 | 说明 |
|---|---|---|
| `mychannel` | `89` | 分析通道：J/psi + Z |
| `myordermode` | `6` | 四缪子组合排序模式（基于质量卡方最小化） |
| `DIMUON_EBE_SCALE` | `1.16` | 逐事例质量误差缩放因子 |
| `DIMUON_WINDOW_NSIGMA_PSI2S` | `3.0` | Z 质量窗口宽度（单位：sigma） |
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

实际数据存放于以下层级结构（由 `SplitAndRun.sh` 的 `BASE` 变量指定）：

```
/storage4/store/user/llchen/st2bak/dataNewVar/
└── Prompt2024/
    └── <YEAR>/                                       # 如 2024B, 2024G …
        └── ParkingDoubleMuonLowMass<j>/              # j = 0..7
            └── RUN3MINI_<YEAR>Mass<j>/
                └── <timestamp>/
                    └── 000N/
                        └── mymultilep_*.root
```

### 跨存储软链接

`2024F`、`2024G`、`2024H`、`2024Iv1`、`2024Iv2` 的年份目录是从 `/storage4` 指向 `/storage1` 的软链接。`SplitAndRun.sh` 在收集文件前会用 `readlink -f` 将路径解析为真实物理路径，使 Condor worker 节点在 `chain->Add()` 时能直接通过 `/storage1` 访问，无需在 worker 上跨链接穿越。

TTree 路径：`mkcands/X_data`

---

## 配置不同数据纪元

处理新数据时，需同步修改以下位置：

| 文件 | 需修改的内容 |
|---|---|
| `generateFolder.sh` | `Year=(...)` 数组 |
| `submit.sh` | `Year=(...)` 数组 |
| `combine.sh` | `Year=(...)` 数组 |
| `cleanup.sh` | `Year=(...)` 数组 及 `NMASS` |
| `RAWcondor/SplitAndRun.sh` | `BASE` 基础路径及 `MASSDIR` 模板 |
| `myntuple.C` | `mychannel`、质量常数、判选条件 |

当前 `Year` 数组（10 个 2024 纪元）：

```bash
Year=("2024B" "2024C" "2024D" "2024Ev1" "2024Ev2" "2024F" "2024G" "2024H" "2024Iv1" "2024Iv2")
NMASS=8
```

---

## 运行环境

Worker 节点通过 CVMFS 初始化 CMSSW 环境：

- **CMSSW 版本**：`CMSSW_15_0_14`
- **平台**：`el8_amd64_gcc12`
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
| **已修复** | `RAWcondor/Run.sh` | CMSSW 版本为 `CMSSW_14_1_4_patch3`，平台为 `slc7_amd64_gcc12`；已更新至 `CMSSW_15_0_14` / `el8_amd64_gcc12` |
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
