#define myntuple_cxx
#include "myntuple.h"
#include <TH2.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <TH3.h>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include "TLorentzVector.h"
#include "TPoint.h"

// Channel and ordering mode flags
#define mychannel   89
#define myordermode  6  // 1 = sort by Phi; 6 = sort by chi-sq to (Z, J/psi) hypothesis

// ============================================================
//  Helper structs and free functions
// ============================================================

struct PairedMuonIdx {
    int p11, p12;  // first  mu+ / mu- index
    int p21, p22;  // second mu+ / mu- index
};

// Swap the two pairing slots between two PairedMuonIdx objects
void swap_two_paired_pair(PairedMuonIdx &a, PairedMuonIdx &b)
{
    int t1 = a.p11, t2 = a.p12;
    a.p11 = b.p11;  a.p12 = b.p12;
    b.p11 = t1;     b.p12 = t2;

    t1 = a.p21;  t2 = a.p22;
    a.p21 = b.p21;  a.p22 = b.p22;
    b.p21 = t1;     b.p22 = t2;
}

// Swap the two pairs within a single PairedMuonIdx
void swap_one_paired_pair(PairedMuonIdx &p)
{
    int t1 = p.p11, t2 = p.p12;
    p.p11 = p.p21;  p.p12 = p.p22;
    p.p21 = t1;     p.p22 = t2;
}

// Swap the two muons within one pair (whichpair = 1 or 2)
void swap_one_pair(PairedMuonIdx &p, int whichpair)
{
    if (whichpair == 1) { int t = p.p11;  p.p11 = p.p12;  p.p12 = t; }
    if (whichpair == 2) { int t = p.p21;  p.p21 = p.p22;  p.p22 = t; }
}

// ---- setOneFourMuVar ----------------------------------------
// Fills out[idx] with the variable from the correct 1234/1324/1423 branch
// based on which pair is stored as the "first pair" in combIdx[idx].

void setOneFourMuVar(
    std::vector<float> *Var1234, std::vector<float> *Var1324, std::vector<float> *Var1423,
    const PairedMuonIdx combIdx[3], int idx, int fourMuIdx, float out[3])
{
    int p11 = combIdx[idx].p11, p12 = combIdx[idx].p12;
    out[idx] = (*Var1234)[fourMuIdx];
    if ((p11 == 0 && p12 == 2) || (p11 == 2 && p12 == 0) ||
        (p11 == 1 && p12 == 3) || (p11 == 3 && p12 == 1))
        out[idx] = (*Var1324)[fourMuIdx];
    if ((p11 == 0 && p12 == 3) || (p11 == 3 && p12 == 0) ||
        (p11 == 1 && p12 == 2) || (p11 == 2 && p12 == 1))
        out[idx] = (*Var1423)[fourMuIdx];
}

void setOneFourMuVar(
    std::vector<double> *Var1234, std::vector<double> *Var1324, std::vector<double> *Var1423,
    const PairedMuonIdx combIdx[3], int idx, int fourMuIdx, float out[3])
{
    int p11 = combIdx[idx].p11, p12 = combIdx[idx].p12;
    out[idx] = (*Var1234)[fourMuIdx];
    if ((p11 == 0 && p12 == 2) || (p11 == 2 && p12 == 0) ||
        (p11 == 1 && p12 == 3) || (p11 == 3 && p12 == 1))
        out[idx] = (*Var1324)[fourMuIdx];
    if ((p11 == 0 && p12 == 3) || (p11 == 3 && p12 == 0) ||
        (p11 == 1 && p12 == 2) || (p11 == 2 && p12 == 1))
        out[idx] = (*Var1423)[fourMuIdx];
}

// ---- setFourMuVars ------------------------------------------
// Fills out[0..2] for all three combinations.

void setFourMuVars(
    std::vector<float> *Var1234, std::vector<float> *Var1324, std::vector<float> *Var1423,
    const PairedMuonIdx combIdx[3], int fourMuIdx, float out[3])
{
    for (int i = 0; i < 3; ++i)
        setOneFourMuVar(Var1234, Var1324, Var1423, combIdx, i, fourMuIdx, out);
}

void setFourMuVars(
    std::vector<double> *Var1234, std::vector<double> *Var1324, std::vector<double> *Var1423,
    const PairedMuonIdx combIdx[3], int fourMuIdx, float out[3])
{
    for (int i = 0; i < 3; ++i)
        setOneFourMuVar(Var1234, Var1324, Var1423, combIdx, i, fourMuIdx, out);
}

// ---- setOneFourMuPairVars -----------------------------------
// Fills out[idx][0] = first-pair variable, out[idx][1] = second-pair variable.
// The six Jpsi variables correspond to the six possible mu-mu pairings:
//   Jpsi1 = mu1-mu2, Jpsi2 = mu3-mu4
//   Jpsi3 = mu1-mu3, Jpsi4 = mu2-mu4
//   Jpsi5 = mu1-mu4, Jpsi6 = mu2-mu3

void setOneFourMuPairVars(
    std::vector<double> *Jpsi1_Mu12, std::vector<double> *Jpsi2_Mu34,
    std::vector<double> *Jpsi3_Mu13, std::vector<double> *Jpsi4_Mu24,
    std::vector<double> *Jpsi5_Mu14, std::vector<double> *Jpsi6_Mu23,
    const PairedMuonIdx combIdx[3], int idx, int fourMuIdx, float out[3][2])
{
    int p11 = combIdx[idx].p11, p12 = combIdx[idx].p12;

    // Default: first pair = mu1-mu2 (Jpsi1), second = mu3-mu4 (Jpsi2)
    out[idx][0] = (*Jpsi1_Mu12)[fourMuIdx];
    out[idx][1] = (*Jpsi2_Mu34)[fourMuIdx];

    if ((p11 == 2 && p12 == 3) || (p11 == 3 && p12 == 2)) {
        out[idx][0] = (*Jpsi2_Mu34)[fourMuIdx];
        out[idx][1] = (*Jpsi1_Mu12)[fourMuIdx];
    }
    if ((p11 == 0 && p12 == 2) || (p11 == 2 && p12 == 0)) {
        out[idx][0] = (*Jpsi3_Mu13)[fourMuIdx];
        out[idx][1] = (*Jpsi4_Mu24)[fourMuIdx];
    }
    if ((p11 == 1 && p12 == 3) || (p11 == 3 && p12 == 1)) {
        out[idx][0] = (*Jpsi4_Mu24)[fourMuIdx];
        out[idx][1] = (*Jpsi3_Mu13)[fourMuIdx];
    }
    if ((p11 == 0 && p12 == 3) || (p11 == 3 && p12 == 0)) {
        out[idx][0] = (*Jpsi5_Mu14)[fourMuIdx];
        out[idx][1] = (*Jpsi6_Mu23)[fourMuIdx];
    }
    if ((p11 == 1 && p12 == 2) || (p11 == 2 && p12 == 1)) {
        out[idx][0] = (*Jpsi6_Mu23)[fourMuIdx];
        out[idx][1] = (*Jpsi5_Mu14)[fourMuIdx];
    }
}

void setOneFourMuPairVars(
    std::vector<float> *Jpsi1_Mu12, std::vector<float> *Jpsi2_Mu34,
    std::vector<float> *Jpsi3_Mu13, std::vector<float> *Jpsi4_Mu24,
    std::vector<float> *Jpsi5_Mu14, std::vector<float> *Jpsi6_Mu23,
    const PairedMuonIdx combIdx[3], int idx, int fourMuIdx, float out[3][2])
{
    int p11 = combIdx[idx].p11, p12 = combIdx[idx].p12;

    out[idx][0] = (*Jpsi1_Mu12)[fourMuIdx];
    out[idx][1] = (*Jpsi2_Mu34)[fourMuIdx];

    if ((p11 == 2 && p12 == 3) || (p11 == 3 && p12 == 2)) {
        out[idx][0] = (*Jpsi2_Mu34)[fourMuIdx];
        out[idx][1] = (*Jpsi1_Mu12)[fourMuIdx];
    }
    if ((p11 == 0 && p12 == 2) || (p11 == 2 && p12 == 0)) {
        out[idx][0] = (*Jpsi3_Mu13)[fourMuIdx];
        out[idx][1] = (*Jpsi4_Mu24)[fourMuIdx];
    }
    if ((p11 == 1 && p12 == 3) || (p11 == 3 && p12 == 1)) {
        out[idx][0] = (*Jpsi4_Mu24)[fourMuIdx];
        out[idx][1] = (*Jpsi3_Mu13)[fourMuIdx];
    }
    if ((p11 == 0 && p12 == 3) || (p11 == 3 && p12 == 0)) {
        out[idx][0] = (*Jpsi5_Mu14)[fourMuIdx];
        out[idx][1] = (*Jpsi6_Mu23)[fourMuIdx];
    }
    if ((p11 == 1 && p12 == 2) || (p11 == 2 && p12 == 1)) {
        out[idx][0] = (*Jpsi6_Mu23)[fourMuIdx];
        out[idx][1] = (*Jpsi5_Mu14)[fourMuIdx];
    }
}

// ---- setFourMuPairsVars -------------------------------------
// Fills out[0..2][0..1] for all three combinations.

void setFourMuPairsVars(
    std::vector<double> *Jpsi1_Mu12, std::vector<double> *Jpsi2_Mu34,
    std::vector<double> *Jpsi3_Mu13, std::vector<double> *Jpsi4_Mu24,
    std::vector<double> *Jpsi5_Mu14, std::vector<double> *Jpsi6_Mu23,
    const PairedMuonIdx combIdx[3], int fourMuIdx, float out[3][2])
{
    for (int i = 0; i < 3; ++i)
        setOneFourMuPairVars(
            Jpsi1_Mu12, Jpsi2_Mu34, Jpsi3_Mu13,
            Jpsi4_Mu24, Jpsi5_Mu14, Jpsi6_Mu23,
            combIdx, i, fourMuIdx, out);
}

void setFourMuPairsVars(
    std::vector<float> *Jpsi1_Mu12, std::vector<float> *Jpsi2_Mu34,
    std::vector<float> *Jpsi3_Mu13, std::vector<float> *Jpsi4_Mu24,
    std::vector<float> *Jpsi5_Mu14, std::vector<float> *Jpsi6_Mu23,
    const PairedMuonIdx combIdx[3], int fourMuIdx, float out[3][2])
{
    for (int i = 0; i < 3; ++i)
        setOneFourMuPairVars(
            Jpsi1_Mu12, Jpsi2_Mu34, Jpsi3_Mu13,
            Jpsi4_Mu24, Jpsi5_Mu14, Jpsi6_Mu23,
            combIdx, i, fourMuIdx, out);
}

// ============================================================
//  myntuple::Loop
// ============================================================

void myntuple::Loop(TString outputname)
{
    if (fChain == 0) return;

    // ---- Physics constants (GeV) ----------------------------
    const double MUON_MASS = 0.1056583745;
    const double JPSI_MASS = 3.096900;
    const double Z_MASS    = 91.188;

    // ---- Analysis cuts ---------------------------------------
    const double MY_ETA_CUT               = 2.40;
    const double MIN_MU_PT                = 3.5;
    const double DIMUON_EBE_SCALE         = 1.16;
    const double DIMUON_WINDOW_NSIGMA_Z   = 3.0;
    const double DIMUON_WINDOW_NSIGMA_JPSI = 3.0;
    const double MIN_DIMUON_VTX_PROB      = 0.005;

    // Set to true to blind the signal region output
    const bool BLIND_SIGNAL = false;

    // ---- Output files ----------------------------------------
    fstream fout_check((outputname + "check_list.txt").Data(), std::ios::out);
    fout_check << "runNo:lumiNo:eventNo:massJpsiJpsi" << std::endl;

    ofstream fout_signal1((outputname + "myfourmuonsignal1.txt").Data());
    ofstream fout_signal2((outputname + "myfourmuonsignal2.txt").Data());

    // ---- Event loop ------------------------------------------
    const Long64_t nentries = fChain->GetEntries();
    Long64_t nbytes = 0, nb = 0;

    for (Long64_t jentry = 0; jentry < nentries; ++jentry) {

        Long64_t ientry = LoadTree(jentry);
        if (ientry < 0) break;
        nb = fChain->GetEntry(jentry);
        nbytes += nb;

        if (jentry % 10000 == 0)
            std::cout << "Processing entry " << jentry << " / " << nentries << std::endl;
        if (Cut(ientry) < 0) continue;

        // ---- Trigger decisions (Run 3 2023 Muon datasets) ----
        // J/psi triggers
        bool trigJpsi3p5Mu2    = false;  // HLT_Dimuon0_Jpsi3p5_Muon2
        bool trigDoubleMu4Jpsi = false;  // HLT_DoubleMu4_3_Jpsi
        bool trigDiMu4_3LowM   = false;  // HLT_DoubleMu4_3_LowMass
        bool trigDimuon25Jpsi  = false;  // HLT_Dimuon25_Jpsi
        // Z triggers
        bool trigIsoMu24       = false;  // HLT_IsoMu24
        bool trigMu17Mu8       = false;  // HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_Mass3p8
        bool trigMu50          = false;  // HLT_Mu50

        for (unsigned int i = 0; i < TrigRes->size(); ++i) {
            if (TrigRes->at(i) != 1) continue;
            const std::string &name = TrigNames->at(i);
            if (name.find("HLT_Dimuon0_Jpsi3p5_Muon2_v")                    != std::string::npos) trigJpsi3p5Mu2    = true;
            if (name.find("HLT_DoubleMu4_3_Jpsi_v")                         != std::string::npos) trigDoubleMu4Jpsi = true;
            if (name.find("HLT_DoubleMu4_3_LowMass_v")                      != std::string::npos) trigDiMu4_3LowM   = true;
            if (name.find("HLT_Dimuon25_Jpsi_v")                            != std::string::npos) trigDimuon25Jpsi  = true;
            if (name.find("HLT_IsoMu24_v")                                  != std::string::npos) trigIsoMu24       = true;
            if (name.find("HLT_Mu17_TrkIsoVVL_Mu8_TrkIsoVVL_DZ_Mass3p8_v") != std::string::npos) trigMu17Mu8       = true;
            if (name.find("HLT_Mu50_v")                                     != std::string::npos) trigMu50          = true;
        }
        const bool passTrigger = trigJpsi3p5Mu2 || trigDoubleMu4Jpsi || trigDiMu4_3LowM
                               || trigDimuon25Jpsi || trigIsoMu24 || trigMu17Mu8 || trigMu50;

        // ---- Four-muon candidate loop ------------------------
        for (unsigned int myFourMuIdx = 0; myFourMuIdx < nMyFourMuon; ++myFourMuIdx) {

            // Four-muon system four-vector
            TLorentzVector fourMuP4;
            fourMuP4.SetXYZM(
                (*MyFourMuonPx)[myFourMuIdx], (*MyFourMuonPy)[myFourMuIdx],
                (*MyFourMuonPz)[myFourMuIdx], (*MyFourMuonMass)[myFourMuIdx]);

            // Muon collection indices for the four tracks
            const int muIdx[4] = {
                (*MyFourMuonMu1Idx)[myFourMuIdx],
                (*MyFourMuonMu2Idx)[myFourMuIdx],
                (*MyFourMuonMu3Idx)[myFourMuIdx],
                (*MyFourMuonMu4Idx)[myFourMuIdx]
            };

            // Integer charges (muCharge is stored as float ±1)
            int fitMuCharge[4];
            for (int k = 0; k < 4; ++k)
                fitMuCharge[k] = static_cast<int>((*muCharge)[muIdx[k]]);

            // Raw (tracker) four-vectors
            std::vector<TLorentzVector> rawMuP4(4);
            for (int k = 0; k < 4; ++k)
                rawMuP4[k].SetXYZM((*muPx)[muIdx[k]], (*muPy)[muIdx[k]], (*muPz)[muIdx[k]], MUON_MASS);

            // Vertex-fit four-vectors
            const float fitPx[4] = {
                (*MyFourMuonMu1Px)[myFourMuIdx], (*MyFourMuonMu2Px)[myFourMuIdx],
                (*MyFourMuonMu3Px)[myFourMuIdx], (*MyFourMuonMu4Px)[myFourMuIdx]
            };
            const float fitPy[4] = {
                (*MyFourMuonMu1Py)[myFourMuIdx], (*MyFourMuonMu2Py)[myFourMuIdx],
                (*MyFourMuonMu3Py)[myFourMuIdx], (*MyFourMuonMu4Py)[myFourMuIdx]
            };
            const float fitPz[4] = {
                (*MyFourMuonMu1Pz)[myFourMuIdx], (*MyFourMuonMu2Pz)[myFourMuIdx],
                (*MyFourMuonMu3Pz)[myFourMuIdx], (*MyFourMuonMu4Pz)[myFourMuIdx]
            };
            std::vector<TLorentzVector> fitMuP4(4);
            for (int k = 0; k < 4; ++k)
                fitMuP4[k].SetXYZM(fitPx[k], fitPy[k], fitPz[k], MUON_MASS);

            // PAT muon ID flags needed for selection / output
            int isPatTightMuon[4], isPatSoftMuon[4];
            for (int k = 0; k < 4; ++k) {
                isPatTightMuon[k] = (*muIsPatTightMuon)[muIdx[k]];
                isPatSoftMuon[k]  = (*muIsPatSoftMuon) [muIdx[k]];
            }

            // ---- Build the three charge-neutral pairings ----
            // myCombIdx[i] = { first-pair (p11,p12), second-pair (p21,p22) }
            PairedMuonIdx myCombIdx[3];
            myCombIdx[0] = {0, 1, 2, 3};
            myCombIdx[1] = {0, 2, 1, 3};
            myCombIdx[2] = {0, 3, 1, 2};

            // Guarantee each combination's first pair is charge-neutral (±±→sum≠0 → swap)
            if ((fitMuCharge[myCombIdx[1].p11] + fitMuCharge[myCombIdx[1].p12]) != 0)
                swap_two_paired_pair(myCombIdx[0], myCombIdx[1]);
            if ((fitMuCharge[myCombIdx[2].p11] + fitMuCharge[myCombIdx[2].p12]) != 0)
                swap_two_paired_pair(myCombIdx[0], myCombIdx[2]);

            // Make the first pair of myCombIdx[0] the ++ pair (sum = +2)
            if ((fitMuCharge[myCombIdx[0].p11] + fitMuCharge[myCombIdx[0].p12]) != 2)
                swap_one_paired_pair(myCombIdx[0]);

            // ---- Order combinations by chi-sq to (Z, J/psi) hypothesis ----
            if (myordermode == 6) {

                // Within each combination, put the higher-mass pair first
                for (int i = 1; i < 3; ++i) {
                    if ((fitMuP4[myCombIdx[i].p11] + fitMuP4[myCombIdx[i].p12]).M() <
                        (fitMuP4[myCombIdx[i].p21] + fitMuP4[myCombIdx[i].p22]).M())
                        swap_one_paired_pair(myCombIdx[i]);
                }

                float massSortArr[3][2], massErrSortArr[3][2];
                setFourMuPairsVars(MyJpsi1Mass_Mu12, MyJpsi2Mass_Mu34,
                                   MyJpsi3Mass_Mu13, MyJpsi4Mass_Mu24,
                                   MyJpsi5Mass_Mu14, MyJpsi6Mass_Mu23,
                                   myCombIdx, myFourMuIdx, massSortArr);
                setFourMuPairsVars(MyJpsi1MassErr_Mu12, MyJpsi2MassErr_Mu34,
                                   MyJpsi3MassErr_Mu13, MyJpsi4MassErr_Mu24,
                                   MyJpsi5MassErr_Mu14, MyJpsi6MassErr_Mu23,
                                   myCombIdx, myFourMuIdx, massErrSortArr);

                // chi-sq distance to the (Z, J/psi) mass hypothesis (EBE scaled)
                auto massChi2 = [&](int i) -> double {
                    return pow((massSortArr[i][0] - Z_MASS)    / (DIMUON_EBE_SCALE * massErrSortArr[i][0]), 2)
                         + pow((massSortArr[i][1] - JPSI_MASS) / (DIMUON_EBE_SCALE * massErrSortArr[i][1]), 2);
                };
                // Best (smallest chi-sq) combination goes to index 1
                if (massChi2(1) > massChi2(2))
                    swap_two_paired_pair(myCombIdx[1], myCombIdx[2]);
            }

            // Ensure mu+ is listed first within each neutral pair (for idx 1, 2)
            for (int i = 1; i < 3; ++i) {
                if (fitMuCharge[myCombIdx[i].p11] != 1) swap_one_pair(myCombIdx[i], 1);
                if (fitMuCharge[myCombIdx[i].p21] != 1) swap_one_pair(myCombIdx[i], 2);
            }

            // ---- Derived variables for all three combinations ----
            float fourMuMass = (fitMuP4[0] + fitMuP4[1] + fitMuP4[2] + fitMuP4[3]).M();

            float my4muMassConstraint[3];
            setFourMuVars(mymass1234JpsiZ, mymass1324JpsiZ, mymass1423JpsiZ,
                          myCombIdx, myFourMuIdx, my4muMassConstraint);

            float myMupMumVtxProb[3][2];
            setFourMuPairsVars(MyJpsi1ChiProb_Mu12, MyJpsi2ChiProb_Mu34,
                               MyJpsi3ChiProb_Mu13, MyJpsi4ChiProb_Mu24,
                               MyJpsi5ChiProb_Mu14, MyJpsi6ChiProb_Mu23,
                               myCombIdx, myFourMuIdx, myMupMumVtxProb);

            float myMupMumCTau[3][2];
            setFourMuPairsVars(MyJpsi1CTau_Mu12, MyJpsi2CTau_Mu34,
                               MyJpsi3CTau_Mu13, MyJpsi4CTau_Mu24,
                               MyJpsi5CTau_Mu14, MyJpsi6CTau_Mu23,
                               myCombIdx, myFourMuIdx, myMupMumCTau);

            float myMupMumMass[3][2];
            setFourMuPairsVars(MyJpsi1Mass_Mu12, MyJpsi2Mass_Mu34,
                               MyJpsi3Mass_Mu13, MyJpsi4Mass_Mu24,
                               MyJpsi5Mass_Mu14, MyJpsi6Mass_Mu23,
                               myCombIdx, myFourMuIdx, myMupMumMass);

            float myMupMumMassErr[3][2];
            setFourMuPairsVars(MyJpsi1MassErr_Mu12, MyJpsi2MassErr_Mu34,
                               MyJpsi3MassErr_Mu13, MyJpsi4MassErr_Mu24,
                               MyJpsi5MassErr_Mu14, MyJpsi6MassErr_Mu23,
                               myCombIdx, myFourMuIdx, myMupMumMassErr);

            // ---- Event-level selection ------------------------
            bool passEta = true;
            for (int k = 0; k < 4; ++k)
                passEta = passEta && (fabs(rawMuP4[k].Eta()) <= MY_ETA_CUT);

            int totalCharge = fitMuCharge[0] + fitMuCharge[1] + fitMuCharge[2] + fitMuCharge[3];

            if (!( (*MyFourMuonVtxCL)[myFourMuIdx] >= 0.001
                && passTrigger
                && passEta
                && totalCharge == 0 ))
                continue;

            // ---- Loop over the two charge-neutral pair combinations ----
            int numDup = 0;
            for (int pairIdx = 1; pairIdx < 3; ++pairIdx) {

                const int p11 = myCombIdx[pairIdx].p11, p12 = myCombIdx[pairIdx].p12;
                const int p21 = myCombIdx[pairIdx].p21, p22 = myCombIdx[pairIdx].p22;

                // Channel-specific per-pair cuts (ch 89 = Z + J/psi)
                bool passChanCut = true;
                if (mychannel == 89) {
                    passChanCut =
                        rawMuP4[p11].Pt() >= 3.5 && rawMuP4[p12].Pt() >= 3.5
                        && isPatTightMuon[p11] && isPatTightMuon[p12];
                }

                if (!( myMupMumVtxProb[pairIdx][0] >= MIN_DIMUON_VTX_PROB
                    && myMupMumVtxProb[pairIdx][1] >= MIN_DIMUON_VTX_PROB
                    && rawMuP4[p11].Pt() >= MIN_MU_PT
                    && rawMuP4[p12].Pt() >= MIN_MU_PT
                    && rawMuP4[p21].Pt() >= 3.5
                    && rawMuP4[p22].Pt() >= 3.5
                    && passChanCut ))
                    continue;

                // ---- Mass window cuts -------------------------
                bool passLooseMassWin = false;
                bool passTightMassWin = false;

                if (mychannel == 89) {
                    bool inJpsiWin = myMupMumMass[pairIdx][1] >= 2.7 && myMupMumMass[pairIdx][1] <= 3.5;
                    bool inZWin    = myMupMumMass[pairIdx][0] >= 66  && myMupMumMass[pairIdx][0] <= 116;
                    passLooseMassWin = inJpsiWin && inZWin;
                    passTightMassWin = passLooseMassWin
                        && fabs(myMupMumMass[pairIdx][0] - Z_MASS)    < DIMUON_EBE_SCALE * DIMUON_WINDOW_NSIGMA_Z    * myMupMumMassErr[pairIdx][0]
                        && fabs(myMupMumMass[pairIdx][1] - JPSI_MASS) < DIMUON_EBE_SCALE * DIMUON_WINDOW_NSIGMA_JPSI * myMupMumMassErr[pairIdx][1];
                }

                if (!passLooseMassWin) continue;

                // Duplicate-combination guard: write only the best pairing per event
                if (numDup >= 1) {
                    ++numDup;
                    continue;
                }

                if (!BLIND_SIGNAL) {
                    TLorentzVector zP4_raw    = rawMuP4[p11] + rawMuP4[p12];
                    TLorentzVector jpsiP4_raw = rawMuP4[p21] + rawMuP4[p22];

                    // Loose mass window output (signal region + sidebands)
                    // 24 columns — see DataColumns in config.py for layout
                    fout_signal2
                        << std::fixed
                        << my4muMassConstraint[pairIdx]          // 0
                        << " " << fourMuMass                     // 1
                        << " " << (fitMuP4[p11]+fitMuP4[p12]).M()// 2  Z mass
                        << " " << (fitMuP4[p21]+fitMuP4[p22]).M()// 3  Jpsi mass
                        << " " << zP4_raw.Pt()                   // 4  Z pT
                        << " " << jpsiP4_raw.Pt()                // 5  Jpsi pT
                        << " " << rawMuP4[p11].Pt()              // 6  Z mu1 pT
                        << " " << rawMuP4[p12].Pt()              // 7  Z mu2 pT
                        << " " << (isPatSoftMuon[p21]+isPatSoftMuon[p22])   // 8
                        << " " << (isPatTightMuon[p11]+isPatTightMuon[p12]) // 9
                        << " " << myMupMumCTau[pairIdx][0]       // 10 ctau Z
                        << " " << myMupMumCTau[pairIdx][1]       // 11 ctau Jpsi
                        << " " << zP4_raw.Rapidity()             // 12 Z rapidity
                        << " " << jpsiP4_raw.Rapidity()          // 13 Jpsi rapidity
                        << " " << rawMuP4[p21].Pt()              // 14 Jpsi mu1 pT
                        << " " << rawMuP4[p22].Pt()              // 15 Jpsi mu2 pT
                        << " " << rawMuP4[p11].Eta()             // 16 Z mu1 eta
                        << " " << rawMuP4[p12].Eta()             // 17 Z mu2 eta
                        << " " << rawMuP4[p21].Eta()             // 18 Jpsi mu1 eta
                        << " " << rawMuP4[p22].Eta()             // 19 Jpsi mu2 eta
                        << " " << myMupMumVtxProb[pairIdx][0]    // 20 vtx prob Z
                        << " " << myMupMumVtxProb[pairIdx][1]    // 21 vtx prob Jpsi
                        << " " << runNum                          // 22
                        << " " << evtNum                          // 23
                        << "\n";

                    // Tight mass window output (signal candidates only)
                    if (passTightMassWin) {
                        fout_signal1
                            << std::fixed
                            << my4muMassConstraint[pairIdx]
                            << " " << fourMuMass
                            << " " << (fitMuP4[p11]+fitMuP4[p12]).M()
                            << " " << (fitMuP4[p21]+fitMuP4[p22]).M()
                            << " " << zP4_raw.Pt()
                            << " " << jpsiP4_raw.Pt()
                            << " " << rawMuP4[p11].Pt()
                            << " " << rawMuP4[p12].Pt()
                            << " " << (isPatSoftMuon[p21]+isPatSoftMuon[p22])
                            << " " << (isPatTightMuon[p11]+isPatTightMuon[p12])
                            << " " << myMupMumCTau[pairIdx][0]
                            << " " << myMupMumCTau[pairIdx][1]
                            << " " << zP4_raw.Rapidity()
                            << " " << jpsiP4_raw.Rapidity()
                            << " " << rawMuP4[p21].Pt()
                            << " " << rawMuP4[p22].Pt()
                            << " " << rawMuP4[p11].Eta()
                            << " " << rawMuP4[p12].Eta()
                            << " " << rawMuP4[p21].Eta()
                            << " " << rawMuP4[p22].Eta()
                            << " " << myMupMumVtxProb[pairIdx][0]
                            << " " << myMupMumVtxProb[pairIdx][1]
                            << " " << runNum
                            << " " << evtNum
                            << "\n";
                    }

                    fout_check << runNum << ":" << lumiNum << ":" << evtNum
                               << ":" << my4muMassConstraint[pairIdx] << std::endl;
                }

                ++numDup;  // count regardless of blinding so deduplication always works

            } // end loop over charge-neutral pair combinations

        } // end four-muon candidate loop

    } // end event loop

} // myntuple::Loop
