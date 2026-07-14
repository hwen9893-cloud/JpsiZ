void runJobs_1()
{
    // Compile myntuple.C with ACLiC on the worker node so the resulting shared
    // library is always built for the worker's actual OS/architecture.
    // This avoids the libssl.so.1.1 / el8-vs-el9 mismatch that occurs when a
    // pre-compiled myntuple_C.so is transferred from an el8 submit node to an
    // el9 worker node.

    TChain *chain = new TChain("mkcands/X_data");

    // --- chain->Add() lines inserted at line 12 by SplitAndRun.sh ---
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_1.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_10.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_100.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_101.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_102.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_103.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_104.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_105.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_106.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_107.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_108.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_109.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_11.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_110.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_111.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_112.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_113.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_114.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_115.root");
    chain->Add("/eos/user/h/hwen/miniAOD_hwen/MINI2024/2024G_MINIv6NANOv15-v1/Muon0/Muon0/RUN3MINI_2024G_MINIv6NANOv15-v1_Muon0/260622_100809/0000/mymultilep_116.root");

    myntuple a(chain);
    a.Loop("output_1_");
}
