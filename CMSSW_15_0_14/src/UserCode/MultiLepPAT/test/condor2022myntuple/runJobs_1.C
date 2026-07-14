void runJobs_1()
 {
	 gSystem->Load("myntuple_C.so");
//	 TChain * chain = new TChain("rootuple/oniaTree","");
//         TChain * chain = new TChain("X_data","");
         TChain * chain = new TChain("mkcands/X_data","");

    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_118.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_117.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_116.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_115.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_114.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_113.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_112.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_111.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_110.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_10.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_109.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_108.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_107.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_106.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_105.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_104.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_103.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_102.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_101.root");
    chain->Add("/home/storage0/users/hongwei/storage2/miniDATA/MINI2024/2024B/Mass0/mymultilep_100.root");
	 myntuple a(chain);
	 a.Loop("output_1.root");
 }
