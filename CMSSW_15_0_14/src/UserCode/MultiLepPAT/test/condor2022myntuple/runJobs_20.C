void runJobs_20()
 {
	 gSystem->Load("myntuple_C.so");
//	 TChain * chain = new TChain("rootuple/oniaTree","");
//         TChain * chain = new TChain("X_data","");
         TChain * chain = new TChain("mkcands/X_data","");

    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1358.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1357.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1356.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1355.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1354.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1353.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1352.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1351.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1350.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_135.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1349.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1348.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1347.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1346.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1345.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1344.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1343.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1342.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1341.root");
    chain->Add("/home/storage0/users/llchen/work/miniDATA/MINI2022/2022C/Mass0/mymultilep_1340.root");
	 myntuple a(chain);
	 a.Loop("output_20.root");
 }
