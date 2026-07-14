//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Thu May  7 00:00:00 2026 by ROOT version 6.30/09
// from TTree X_data/X(3872) Data
// found on file: root://eoshome-h.cern.ch//eos/user/h/hwen/miniAOD_hwen/MINI2023/2023B_v1/Muon0/Muon0/RUN3MINI_2023Bver1Muon0/260505_132135/0000/mymultilep_1.root
//////////////////////////////////////////////////////////

#ifndef myntuple_h
#define myntuple_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.
#include "vector"
#include "vector"
#include "vector"
#include "vector"
#include "vector"
#include "vector"

class myntuple {
public :
   TTree          *fChain;   //!pointer to the analyzed TTree or TChain
   Int_t           fCurrent; //!current Tree number in a TChain

// Fixed size dimensions of array or collections stored in the TTree if any.

   // Declaration of leaf types
   vector<unsigned int> *TrigRes;
   vector<string>  *TrigNames;
   vector<string>  *MatchTriggerNames;
   vector<unsigned int> *L1TrigRes;
   UInt_t          evtNum;
   UInt_t          runNum;
   UInt_t          lumiNum;
   UInt_t          nGoodPrimVtx;
   Float16_t       mybxlumicorr;
   Float16_t       myrawbxlumi;
   Float16_t       priVtxX;
   Float16_t       priVtxY;
   Float16_t       priVtxZ;
   Float16_t       priVtxXE;
   Float16_t       priVtxYE;
   Float16_t       priVtxZE;
   Float16_t       priVtxChiNorm;
   Float16_t       priVtxChi;
   Float16_t       priVtxCL;
   UInt_t          nMu;
   vector<float>   *muPx;
   vector<float>   *muPy;
   vector<float>   *muPz;
   vector<float>   *muD0;
   vector<float>   *muD0E;
   vector<float>   *muDz;
   vector<float>   *muChi2;
   vector<float>   *muGlChi2;
   vector<float>   *mufHits;
   vector<bool>    *muFirstBarrel;
   vector<bool>    *muFirstEndCap;
   vector<float>   *muDzVtx;
   vector<float>   *muDxyVtx;
   vector<int>     *muNDF;
   vector<int>     *muGlNDF;
   vector<int>     *muPhits;
   vector<int>     *muShits;
   vector<int>     *muGlMuHits;
   vector<int>     *muType;
   vector<int>     *muQual;
   vector<int>     *muTrack;
   vector<float>   *muCharge;
   vector<float>   *muIsoratio;
   vector<int>     *munMatchedSeg;
   vector<int>     *muIsPatLooseMuon;
   vector<int>     *muIsPatTightMuon;
   vector<int>     *muIsPatSoftMuon;
   vector<int>     *muIsPatMediumMuon;
   vector<int>     *muIsPatHybridMuon;
   vector<int>     *muIsJpsiTrigMatch;
   vector<int>     *muIsZTrigMatch;
   vector<float>   *muMVAMuonID;
   vector<float>   *musegmentCompatibility;
   vector<int>     *muUpsVrtxMatch;
   vector<int>     *muL3TriggerMatch;
   UInt_t          nMyFourMuon;
   vector<bool>    *MyFourMuonTrigMatch;
   vector<int>     *MyFourMuonChg;
   vector<float>   *MyFourMuonMass;
   vector<float>   *MyFourMuonMassErr;
   vector<float>   *MyFourMuonCTau;
   vector<float>   *MyFourMuonCTauErr;
   vector<int>     *MyHitBeforeVrtx;
   vector<int>     *MyMissAfterVrtx;
   vector<float>   *My1234Mass;
   vector<float>   *My1324Mass;
   vector<float>   *My1423Mass;
   vector<double>  *My1234JpsiDisXY;
   vector<double>  *My1324JpsiDisXY;
   vector<double>  *My1423JpsiDisXY;
   vector<double>  *My1234JpsiDisZ;
   vector<double>  *My1324JpsiDisZ;
   vector<double>  *My1423JpsiDisZ;
   vector<double>  *MyJpsi1CTau_Mu12;
   vector<double>  *MyJpsi1CTauErr_Mu12;
   vector<double>  *MyJpsi1ChiProb_Mu12;
   vector<int>     *MyJpsi1HitsBeforeMu12;
   vector<int>     *MyJpsi1MissAfterMu12;
   vector<double>  *MyJpsi2CTau_Mu34;
   vector<double>  *MyJpsi2CTauErr_Mu34;
   vector<double>  *MyJpsi2ChiProb_Mu34;
   vector<int>     *MyJpsi2HitsBeforeMu34;
   vector<int>     *MyJpsi2MissAfterMu34;
   vector<double>  *MyJpsi3CTau_Mu13;
   vector<double>  *MyJpsi3CTauErr_Mu13;
   vector<double>  *MyJpsi3ChiProb_Mu13;
   vector<int>     *MyJpsi3HitsBeforeMu13;
   vector<int>     *MyJpsi3MissAfterMu13;
   vector<double>  *MyJpsi4CTau_Mu24;
   vector<double>  *MyJpsi4CTauErr_Mu24;
   vector<double>  *MyJpsi4ChiProb_Mu24;
   vector<int>     *MyJpsi4HitsBeforeMu24;
   vector<int>     *MyJpsi4MissAfterMu24;
   vector<double>  *MyJpsi5CTau_Mu14;
   vector<double>  *MyJpsi5CTauErr_Mu14;
   vector<double>  *MyJpsi5ChiProb_Mu14;
   vector<int>     *MyJpsi5HitsBeforeMu14;
   vector<int>     *MyJpsi5MissAfterMu14;
   vector<double>  *MyJpsi6CTau_Mu23;
   vector<double>  *MyJpsi6CTauErr_Mu23;
   vector<double>  *MyJpsi6ChiProb_Mu23;
   vector<int>     *MyJpsi6HitsBeforeMu23;
   vector<int>     *MyJpsi6MissAfterMu23;
   vector<float>   *MyJpsi1Mass_Mu12;
   vector<float>   *MyJpsi1MassErr_Mu12;
   vector<float>   *MyJpsi2Mass_Mu34;
   vector<float>   *MyJpsi2MassErr_Mu34;
   vector<float>   *MyJpsi3Mass_Mu13;
   vector<float>   *MyJpsi3MassErr_Mu13;
   vector<float>   *MyJpsi4Mass_Mu24;
   vector<float>   *MyJpsi4MassErr_Mu24;
   vector<float>   *MyJpsi5Mass_Mu14;
   vector<float>   *MyJpsi5MassErr_Mu14;
   vector<float>   *MyJpsi6Mass_Mu23;
   vector<float>   *MyJpsi6MassErr_Mu23;
   vector<int>     *MyFourMuonOverlap12;
   vector<int>     *MyFourMuonOverlap13;
   vector<int>     *MyFourMuonOverlap14;
   vector<int>     *MyFourMuonOverlap23;
   vector<int>     *MyFourMuonOverlap24;
   vector<int>     *MyFourMuonOverlap34;
   vector<int>     *MyFourMuonSharedSeg12;
   vector<int>     *MyFourMuonSharedSeg13;
   vector<int>     *MyFourMuonSharedSeg14;
   vector<int>     *MyFourMuonSharedSeg23;
   vector<int>     *MyFourMuonSharedSeg24;
   vector<int>     *MyFourMuonSharedSeg34;
   vector<float>   *MyFourMuonVtxCL;
   vector<float>   *MyFourMuonVtxC2;
   vector<float>   *MyFourMuonPx;
   vector<float>   *MyFourMuonPy;
   vector<float>   *MyFourMuonPz;
   vector<float>   *MyFourMuonDecayVtxX;
   vector<float>   *MyFourMuonDecayVtxY;
   vector<float>   *MyFourMuonDecayVtxZ;
   vector<float>   *MyFourMuonDecayVtxXE;
   vector<float>   *MyFourMuonDecayVtxYE;
   vector<float>   *MyFourMuonDecayVtxZE;
   vector<int>     *MyFourMuonMu1Idx;
   vector<int>     *MyFourMuonMu2Idx;
   vector<float>   *MyFourMuonMu2Px;
   vector<float>   *MyFourMuonMu2Py;
   vector<float>   *MyFourMuonMu2Pz;
   vector<float>   *MyFourMuonMu1Px;
   vector<float>   *MyFourMuonMu1Py;
   vector<float>   *MyFourMuonMu1Pz;
   vector<float>   *MyFourMuonMu2fChi2;
   vector<int>     *MyFourMuonMu2fNDF;
   vector<float>   *MyFourMuonMu1fChi2;
   vector<int>     *MyFourMuonMu1fNDF;
   vector<float>   *MyFourMuoncosAlpha;
   vector<float>   *MyFourMuonFLSig;
   vector<float>   *MyFourMuonrVtxMag2D;
   vector<float>   *MyFourMuonsigmaRvtxMag2D;
   vector<float>   *MyFourMuonTrkIsoOverFourMuSumpt;
   vector<float>   *MyFourMuonTrkIsoOverFourMuVectpt;
   vector<int>     *MyFourMuonMu3fNDF;
   vector<int>     *MyFourMuonMu3Idx;
   vector<float>   *MyFourMuonMu3Px;
   vector<float>   *MyFourMuonMu3Py;
   vector<float>   *MyFourMuonMu3Pz;
   vector<float>   *MyFourMuonMu3fChi2;
   vector<int>     *MyFourMuonMu4fNDF;
   vector<int>     *MyFourMuonMu4Idx;
   vector<float>   *MyFourMuonMu4Px;
   vector<float>   *MyFourMuonMu4Py;
   vector<float>   *MyFourMuonMu4Pz;
   vector<float>   *MyFourMuonMu4fChi2;
   vector<float>   *mymass1234JpsiZ;
   vector<float>   *mymass1324JpsiZ;
   vector<float>   *mymass1423JpsiZ;
   vector<float>   *myX1JpsiZChiProb;
   vector<float>   *myX2JpsiZChiProb;
   vector<float>   *myX3JpsiZChiProb;
   vector<float>   *myX4JpsiZChiProb;
   vector<float>   *myX5JpsiZChiProb;
   vector<float>   *myX6JpsiZChiProb;
   vector<float>   *my4muVtxCL1234JpsiZ;
   vector<float>   *myX1Px1234JpsiZ;
   vector<float>   *myX1Py1234JpsiZ;
   vector<float>   *myX1Pz1234JpsiZ;
   vector<float>   *myX1M1234JpsiZ;
   vector<float>   *myX2Px1234JpsiZ;
   vector<float>   *myX2Py1234JpsiZ;
   vector<float>   *myX2Pz1234JpsiZ;
   vector<float>   *myX2M1234JpsiZ;
   vector<float>   *my4muVtxCL1324JpsiZ;
   vector<float>   *myX3Px1324JpsiZ;
   vector<float>   *myX3Py1324JpsiZ;
   vector<float>   *myX3Pz1324JpsiZ;
   vector<float>   *myX3M1324JpsiZ;
   vector<float>   *myX4Px1324JpsiZ;
   vector<float>   *myX4Py1324JpsiZ;
   vector<float>   *myX4Pz1324JpsiZ;
   vector<float>   *myX4M1324JpsiZ;
   vector<float>   *my4muVtxCL1423JpsiZ;
   vector<float>   *myX5Px1423JpsiZ;
   vector<float>   *myX5Py1423JpsiZ;
   vector<float>   *myX5Pz1423JpsiZ;
   vector<float>   *myX5M1423JpsiZ;
   vector<float>   *myX6Px1423JpsiZ;
   vector<float>   *myX6Py1423JpsiZ;
   vector<float>   *myX6Pz1423JpsiZ;
   vector<float>   *myX6M1423JpsiZ;

   // List of branches
   TBranch        *b_TrigRes;   //!
   TBranch        *b_TrigNames;   //!
   TBranch        *b_MatchTriggerNames;   //!
   TBranch        *b_L1TrigRes;   //!
   TBranch        *b_evtNum;   //!
   TBranch        *b_runNum;   //!
   TBranch        *b_lumiNum;   //!
   TBranch        *b_nGoodPrimVtx;   //!
   TBranch        *b_f;   //!
   TBranch        *b_nMu;   //!
   TBranch        *b_muPx;   //!
   TBranch        *b_muPy;   //!
   TBranch        *b_muPz;   //!
   TBranch        *b_muD0;   //!
   TBranch        *b_muD0E;   //!
   TBranch        *b_muDz;   //!
   TBranch        *b_muChi2;   //!
   TBranch        *b_muGlChi2;   //!
   TBranch        *b_mufHits;   //!
   TBranch        *b_muFirstBarrel;   //!
   TBranch        *b_muFirstEndCap;   //!
   TBranch        *b_muDzVtx;   //!
   TBranch        *b_muDxyVtx;   //!
   TBranch        *b_muNDF;   //!
   TBranch        *b_muGlNDF;   //!
   TBranch        *b_muPhits;   //!
   TBranch        *b_muShits;   //!
   TBranch        *b_muGlMuHits;   //!
   TBranch        *b_muType;   //!
   TBranch        *b_muQual;   //!
   TBranch        *b_muTrack;   //!
   TBranch        *b_muCharge;   //!
   TBranch        *b_muIsoratio;   //!
   TBranch        *b_munMatchedSeg;   //!
   TBranch        *b_muIsPatLooseMuon;   //!
   TBranch        *b_muIsPatTightMuon;   //!
   TBranch        *b_muIsPatSoftMuon;   //!
   TBranch        *b_muIsPatMediumMuon;   //!
   TBranch        *b_muIsPatHybridMuon;   //!
   TBranch        *b_muIsJpsiTrigMatch;   //!
   TBranch        *b_muIsZTrigMatch;   //!
   TBranch        *b_muMVAMuonID;   //!
   TBranch        *b_musegmentCompatibility;   //!
   TBranch        *b_muUpsVrtxMatch;   //!
   TBranch        *b_muL3TriggerMatch;   //!
   TBranch        *b_nMyFourMuon;   //!
   TBranch        *b_MyFourMuonTrigMatch;   //!
   TBranch        *b_MyFourMuonChg;   //!
   TBranch        *b_MyFourMuonMass;   //!
   TBranch        *b_MyFourMuonMassErr;   //!
   TBranch        *b_MyFourMuonCTau;   //!
   TBranch        *b_MyFourMuonCTauErr;   //!
   TBranch        *b_MyHitBeforeVrtx;   //!
   TBranch        *b_MyMissAfterVrtx;   //!
   TBranch        *b_My1234Mass;   //!
   TBranch        *b_My1324Mass;   //!
   TBranch        *b_My1423Mass;   //!
   TBranch        *b_My1234JpsiDisXY;   //!
   TBranch        *b_My1324JpsiDisXY;   //!
   TBranch        *b_My1423JpsiDisXY;   //!
   TBranch        *b_My1234JpsiDisZ;   //!
   TBranch        *b_My1324JpsiDisZ;   //!
   TBranch        *b_My1423JpsiDisZ;   //!
   TBranch        *b_MyJpsi1CTau_Mu12;   //!
   TBranch        *b_MyJpsi1CTauErr_Mu12;   //!
   TBranch        *b_MyJpsi1ChiProb_Mu12;   //!
   TBranch        *b_MyJpsi1HitsBeforeMu12;   //!
   TBranch        *b_MyJpsi1MissAfterMu12;   //!
   TBranch        *b_MyJpsi2CTau_Mu34;   //!
   TBranch        *b_MyJpsi2CTauErr_Mu34;   //!
   TBranch        *b_MyJpsi2ChiProb_Mu34;   //!
   TBranch        *b_MyJpsi2HitsBeforeMu34;   //!
   TBranch        *b_MyJpsi2MissAfterMu34;   //!
   TBranch        *b_MyJpsi3CTau_Mu13;   //!
   TBranch        *b_MyJpsi3CTauErr_Mu13;   //!
   TBranch        *b_MyJpsi3ChiProb_Mu13;   //!
   TBranch        *b_MyJpsi3HitsBeforeMu13;   //!
   TBranch        *b_MyJpsi3MissAfterMu13;   //!
   TBranch        *b_MyJpsi4CTau_Mu24;   //!
   TBranch        *b_MyJpsi4CTauErr_Mu24;   //!
   TBranch        *b_MyJpsi4ChiProb_Mu24;   //!
   TBranch        *b_MyJpsi4HitsBeforeMu24;   //!
   TBranch        *b_MyJpsi4MissAfterMu24;   //!
   TBranch        *b_MyJpsi5CTau_Mu14;   //!
   TBranch        *b_MyJpsi5CTauErr_Mu14;   //!
   TBranch        *b_MyJpsi5ChiProb_Mu14;   //!
   TBranch        *b_MyJpsi5HitsBeforeMu14;   //!
   TBranch        *b_MyJpsi5MissAfterMu14;   //!
   TBranch        *b_MyJpsi6CTau_Mu23;   //!
   TBranch        *b_MyJpsi6CTauErr_Mu23;   //!
   TBranch        *b_MyJpsi6ChiProb_Mu23;   //!
   TBranch        *b_MyJpsi6HitsBeforeMu23;   //!
   TBranch        *b_MyJpsi6MissAfterMu23;   //!
   TBranch        *b_MyJpsi1Mass_Mu12;   //!
   TBranch        *b_MyJpsi1MassErr_Mu12;   //!
   TBranch        *b_MyJpsi2Mass_Mu34;   //!
   TBranch        *b_MyJpsi2MassErr_Mu34;   //!
   TBranch        *b_MyJpsi3Mass_Mu13;   //!
   TBranch        *b_MyJpsi3MassErr_Mu13;   //!
   TBranch        *b_MyJpsi4Mass_Mu24;   //!
   TBranch        *b_MyJpsi4MassErr_Mu24;   //!
   TBranch        *b_MyJpsi5Mass_Mu14;   //!
   TBranch        *b_MyJpsi5MassErr_Mu14;   //!
   TBranch        *b_MyJpsi6Mass_Mu23;   //!
   TBranch        *b_MyJpsi6MassErr_Mu23;   //!
   TBranch        *b_MyFourMuonOverlap12;   //!
   TBranch        *b_MyFourMuonOverlap13;   //!
   TBranch        *b_MyFourMuonOverlap14;   //!
   TBranch        *b_MyFourMuonOverlap23;   //!
   TBranch        *b_MyFourMuonOverlap24;   //!
   TBranch        *b_MyFourMuonOverlap34;   //!
   TBranch        *b_MyFourMuonSharedSeg12;   //!
   TBranch        *b_MyFourMuonSharedSeg13;   //!
   TBranch        *b_MyFourMuonSharedSeg14;   //!
   TBranch        *b_MyFourMuonSharedSeg23;   //!
   TBranch        *b_MyFourMuonSharedSeg24;   //!
   TBranch        *b_MyFourMuonSharedSeg34;   //!
   TBranch        *b_MyFourMuonVtxCL;   //!
   TBranch        *b_MyFourMuonVtxC2;   //!
   TBranch        *b_MyFourMuonPx;   //!
   TBranch        *b_MyFourMuonPy;   //!
   TBranch        *b_MyFourMuonPz;   //!
   TBranch        *b_MyFourMuonDecayVtxX;   //!
   TBranch        *b_MyFourMuonDecayVtxY;   //!
   TBranch        *b_MyFourMuonDecayVtxZ;   //!
   TBranch        *b_MyFourMuonDecayVtxXE;   //!
   TBranch        *b_MyFourMuonDecayVtxYE;   //!
   TBranch        *b_MyFourMuonDecayVtxZE;   //!
   TBranch        *b_MyFourMuonMu1Idx;   //!
   TBranch        *b_MyFourMuonMu2Idx;   //!
   TBranch        *b_MyFourMuonMu2Px;   //!
   TBranch        *b_MyFourMuonMu2Py;   //!
   TBranch        *b_MyFourMuonMu2Pz;   //!
   TBranch        *b_MyFourMuonMu1Px;   //!
   TBranch        *b_MyFourMuonMu1Py;   //!
   TBranch        *b_MyFourMuonMu1Pz;   //!
   TBranch        *b_MyFourMuonMu2fChi2;   //!
   TBranch        *b_MyFourMuonMu2fNDF;   //!
   TBranch        *b_MyFourMuonMu1fChi2;   //!
   TBranch        *b_MyFourMuonMu1fNDF;   //!
   TBranch        *b_MyFourMuoncosAlpha;   //!
   TBranch        *b_MyFourMuonFLSig;   //!
   TBranch        *b_MyFourMuonrVtxMag2D;   //!
   TBranch        *b_MyFourMuonsigmaRvtxMag2D;   //!
   TBranch        *b_MyFourMuonTrkIsoOverFourMuSumpt;   //!
   TBranch        *b_MyFourMuonTrkIsoOverFourMuVectpt;   //!
   TBranch        *b_MyFourMuonMu3fNDF;   //!
   TBranch        *b_MyFourMuonMu3Idx;   //!
   TBranch        *b_MyFourMuonMu3Px;   //!
   TBranch        *b_MyFourMuonMu3Py;   //!
   TBranch        *b_MyFourMuonMu3Pz;   //!
   TBranch        *b_MyFourMuonMu3fChi2;   //!
   TBranch        *b_MyFourMuonMu4fNDF;   //!
   TBranch        *b_MyFourMuonMu4Idx;   //!
   TBranch        *b_MyFourMuonMu4Px;   //!
   TBranch        *b_MyFourMuonMu4Py;   //!
   TBranch        *b_MyFourMuonMu4Pz;   //!
   TBranch        *b_MyFourMuonMu4fChi2;   //!
   TBranch        *b_mymass1234JpsiZ;   //!
   TBranch        *b_mymass1324JpsiZ;   //!
   TBranch        *b_mymass1423JpsiZ;   //!
   TBranch        *b_myX1JpsiZChiProb;   //!
   TBranch        *b_myX2JpsiZChiProb;   //!
   TBranch        *b_myX3JpsiZChiProb;   //!
   TBranch        *b_myX4JpsiZChiProb;   //!
   TBranch        *b_myX5JpsiZChiProb;   //!
   TBranch        *b_myX6JpsiZChiProb;   //!
   TBranch        *b_my4muVtxCL1234JpsiZ;   //!
   TBranch        *b_myX1Px1234JpsiZ;   //!
   TBranch        *b_myX1Py1234JpsiZ;   //!
   TBranch        *b_myX1Pz1234JpsiZ;   //!
   TBranch        *b_myX1M1234JpsiZ;   //!
   TBranch        *b_myX2Px1234JpsiZ;   //!
   TBranch        *b_myX2Py1234JpsiZ;   //!
   TBranch        *b_myX2Pz1234JpsiZ;   //!
   TBranch        *b_myX2M1234JpsiZ;   //!
   TBranch        *b_my4muVtxCL1324JpsiZ;   //!
   TBranch        *b_myX3Px1324JpsiZ;   //!
   TBranch        *b_myX3Py1324JpsiZ;   //!
   TBranch        *b_myX3Pz1324JpsiZ;   //!
   TBranch        *b_myX3M1324JpsiZ;   //!
   TBranch        *b_myX4Px1324JpsiZ;   //!
   TBranch        *b_myX4Py1324JpsiZ;   //!
   TBranch        *b_myX4Pz1324JpsiZ;   //!
   TBranch        *b_myX4M1324JpsiZ;   //!
   TBranch        *b_my4muVtxCL1423JpsiZ;   //!
   TBranch        *b_myX5Px1423JpsiZ;   //!
   TBranch        *b_myX5Py1423JpsiZ;   //!
   TBranch        *b_myX5Pz1423JpsiZ;   //!
   TBranch        *b_myX5M1423JpsiZ;   //!
   TBranch        *b_myX6Px1423JpsiZ;   //!
   TBranch        *b_myX6Py1423JpsiZ;   //!
   TBranch        *b_myX6Pz1423JpsiZ;   //!
   TBranch        *b_myX6M1423JpsiZ;   //!

   myntuple(TTree *tree=0);
   virtual ~myntuple();
   virtual Int_t    Cut(Long64_t entry);
   virtual Int_t    GetEntry(Long64_t entry);
   virtual Long64_t LoadTree(Long64_t entry);
   virtual void     Init(TTree *tree);
   virtual void     Loop(TString outputname);
   virtual Bool_t   Notify();
   virtual void     Show(Long64_t entry = -1);
};

#endif

#ifdef myntuple_cxx
myntuple::myntuple(TTree *tree) : fChain(0) 
{
// if parameter tree is not specified (or zero), connect the file
// used to generate this class and read the Tree.
   if (tree == 0) {
      TFile *f = (TFile*)gROOT->GetListOfFiles()->FindObject("root://eoshome-h.cern.ch//eos/user/h/hwen/miniAOD_hwen/MINI2023/2023B_v1/Muon0/Muon0/RUN3MINI_2023Bver1Muon0/260505_132135/0000/mymultilep_1.root");
      if (!f || !f->IsOpen()) {
         f = new TFile("root://eoshome-h.cern.ch//eos/user/h/hwen/miniAOD_hwen/MINI2023/2023B_v1/Muon0/Muon0/RUN3MINI_2023Bver1Muon0/260505_132135/0000/mymultilep_1.root");
      }
      TDirectory * dir = (TDirectory*)f->Get("root://eoshome-h.cern.ch//eos/user/h/hwen/miniAOD_hwen/MINI2023/2023B_v1/Muon0/Muon0/RUN3MINI_2023Bver1Muon0/260505_132135/0000/mymultilep_1.root:/mkcands");
      dir->GetObject("X_data",tree);

   }
   Init(tree);
}

myntuple::~myntuple()
{
   if (!fChain) return;
   delete fChain->GetCurrentFile();
}

Int_t myntuple::GetEntry(Long64_t entry)
{
// Read contents of entry.
   if (!fChain) return 0;
   return fChain->GetEntry(entry);
}
Long64_t myntuple::LoadTree(Long64_t entry)
{
// Set the environment to read one entry
   if (!fChain) return -5;
   Long64_t centry = fChain->LoadTree(entry);
   if (centry < 0) return centry;
   if (fChain->GetTreeNumber() != fCurrent) {
      fCurrent = fChain->GetTreeNumber();
      Notify();
   }
   return centry;
}

void myntuple::Init(TTree *tree)
{
   // The Init() function is called when the selector needs to initialize
   // a new tree or chain. Typically here the branch addresses and branch
   // pointers of the tree will be set.
   // It is normally not necessary to make changes to the generated
   // code, but the routine can be extended by the user if needed.
   // Init() will be called many times when running on PROOF
   // (once per file to be processed).

   // Set object pointer
   TrigRes = 0;
   TrigNames = 0;
   MatchTriggerNames = 0;
   L1TrigRes = 0;
   muPx = 0;
   muPy = 0;
   muPz = 0;
   muD0 = 0;
   muD0E = 0;
   muDz = 0;
   muChi2 = 0;
   muGlChi2 = 0;
   mufHits = 0;
   muFirstBarrel = 0;
   muFirstEndCap = 0;
   muDzVtx = 0;
   muDxyVtx = 0;
   muNDF = 0;
   muGlNDF = 0;
   muPhits = 0;
   muShits = 0;
   muGlMuHits = 0;
   muType = 0;
   muQual = 0;
   muTrack = 0;
   muCharge = 0;
   muIsoratio = 0;
   munMatchedSeg = 0;
   muIsPatLooseMuon = 0;
   muIsPatTightMuon = 0;
   muIsPatSoftMuon = 0;
   muIsPatMediumMuon = 0;
   muIsPatHybridMuon = 0;
   muIsJpsiTrigMatch = 0;
   muIsZTrigMatch = 0;
   muMVAMuonID = 0;
   musegmentCompatibility = 0;
   muUpsVrtxMatch = 0;
   muL3TriggerMatch = 0;
   MyFourMuonTrigMatch = 0;
   MyFourMuonChg = 0;
   MyFourMuonMass = 0;
   MyFourMuonMassErr = 0;
   MyFourMuonCTau = 0;
   MyFourMuonCTauErr = 0;
   MyHitBeforeVrtx = 0;
   MyMissAfterVrtx = 0;
   My1234Mass = 0;
   My1324Mass = 0;
   My1423Mass = 0;
   My1234JpsiDisXY = 0;
   My1324JpsiDisXY = 0;
   My1423JpsiDisXY = 0;
   My1234JpsiDisZ = 0;
   My1324JpsiDisZ = 0;
   My1423JpsiDisZ = 0;
   MyJpsi1CTau_Mu12 = 0;
   MyJpsi1CTauErr_Mu12 = 0;
   MyJpsi1ChiProb_Mu12 = 0;
   MyJpsi1HitsBeforeMu12 = 0;
   MyJpsi1MissAfterMu12 = 0;
   MyJpsi2CTau_Mu34 = 0;
   MyJpsi2CTauErr_Mu34 = 0;
   MyJpsi2ChiProb_Mu34 = 0;
   MyJpsi2HitsBeforeMu34 = 0;
   MyJpsi2MissAfterMu34 = 0;
   MyJpsi3CTau_Mu13 = 0;
   MyJpsi3CTauErr_Mu13 = 0;
   MyJpsi3ChiProb_Mu13 = 0;
   MyJpsi3HitsBeforeMu13 = 0;
   MyJpsi3MissAfterMu13 = 0;
   MyJpsi4CTau_Mu24 = 0;
   MyJpsi4CTauErr_Mu24 = 0;
   MyJpsi4ChiProb_Mu24 = 0;
   MyJpsi4HitsBeforeMu24 = 0;
   MyJpsi4MissAfterMu24 = 0;
   MyJpsi5CTau_Mu14 = 0;
   MyJpsi5CTauErr_Mu14 = 0;
   MyJpsi5ChiProb_Mu14 = 0;
   MyJpsi5HitsBeforeMu14 = 0;
   MyJpsi5MissAfterMu14 = 0;
   MyJpsi6CTau_Mu23 = 0;
   MyJpsi6CTauErr_Mu23 = 0;
   MyJpsi6ChiProb_Mu23 = 0;
   MyJpsi6HitsBeforeMu23 = 0;
   MyJpsi6MissAfterMu23 = 0;
   MyJpsi1Mass_Mu12 = 0;
   MyJpsi1MassErr_Mu12 = 0;
   MyJpsi2Mass_Mu34 = 0;
   MyJpsi2MassErr_Mu34 = 0;
   MyJpsi3Mass_Mu13 = 0;
   MyJpsi3MassErr_Mu13 = 0;
   MyJpsi4Mass_Mu24 = 0;
   MyJpsi4MassErr_Mu24 = 0;
   MyJpsi5Mass_Mu14 = 0;
   MyJpsi5MassErr_Mu14 = 0;
   MyJpsi6Mass_Mu23 = 0;
   MyJpsi6MassErr_Mu23 = 0;
   MyFourMuonOverlap12 = 0;
   MyFourMuonOverlap13 = 0;
   MyFourMuonOverlap14 = 0;
   MyFourMuonOverlap23 = 0;
   MyFourMuonOverlap24 = 0;
   MyFourMuonOverlap34 = 0;
   MyFourMuonSharedSeg12 = 0;
   MyFourMuonSharedSeg13 = 0;
   MyFourMuonSharedSeg14 = 0;
   MyFourMuonSharedSeg23 = 0;
   MyFourMuonSharedSeg24 = 0;
   MyFourMuonSharedSeg34 = 0;
   MyFourMuonVtxCL = 0;
   MyFourMuonVtxC2 = 0;
   MyFourMuonPx = 0;
   MyFourMuonPy = 0;
   MyFourMuonPz = 0;
   MyFourMuonDecayVtxX = 0;
   MyFourMuonDecayVtxY = 0;
   MyFourMuonDecayVtxZ = 0;
   MyFourMuonDecayVtxXE = 0;
   MyFourMuonDecayVtxYE = 0;
   MyFourMuonDecayVtxZE = 0;
   MyFourMuonMu1Idx = 0;
   MyFourMuonMu2Idx = 0;
   MyFourMuonMu2Px = 0;
   MyFourMuonMu2Py = 0;
   MyFourMuonMu2Pz = 0;
   MyFourMuonMu1Px = 0;
   MyFourMuonMu1Py = 0;
   MyFourMuonMu1Pz = 0;
   MyFourMuonMu2fChi2 = 0;
   MyFourMuonMu2fNDF = 0;
   MyFourMuonMu1fChi2 = 0;
   MyFourMuonMu1fNDF = 0;
   MyFourMuoncosAlpha = 0;
   MyFourMuonFLSig = 0;
   MyFourMuonrVtxMag2D = 0;
   MyFourMuonsigmaRvtxMag2D = 0;
   MyFourMuonTrkIsoOverFourMuSumpt = 0;
   MyFourMuonTrkIsoOverFourMuVectpt = 0;
   MyFourMuonMu3fNDF = 0;
   MyFourMuonMu3Idx = 0;
   MyFourMuonMu3Px = 0;
   MyFourMuonMu3Py = 0;
   MyFourMuonMu3Pz = 0;
   MyFourMuonMu3fChi2 = 0;
   MyFourMuonMu4fNDF = 0;
   MyFourMuonMu4Idx = 0;
   MyFourMuonMu4Px = 0;
   MyFourMuonMu4Py = 0;
   MyFourMuonMu4Pz = 0;
   MyFourMuonMu4fChi2 = 0;
   mymass1234JpsiZ = 0;
   mymass1324JpsiZ = 0;
   mymass1423JpsiZ = 0;
   myX1JpsiZChiProb = 0;
   myX2JpsiZChiProb = 0;
   myX3JpsiZChiProb = 0;
   myX4JpsiZChiProb = 0;
   myX5JpsiZChiProb = 0;
   myX6JpsiZChiProb = 0;
   my4muVtxCL1234JpsiZ = 0;
   myX1Px1234JpsiZ = 0;
   myX1Py1234JpsiZ = 0;
   myX1Pz1234JpsiZ = 0;
   myX1M1234JpsiZ = 0;
   myX2Px1234JpsiZ = 0;
   myX2Py1234JpsiZ = 0;
   myX2Pz1234JpsiZ = 0;
   myX2M1234JpsiZ = 0;
   my4muVtxCL1324JpsiZ = 0;
   myX3Px1324JpsiZ = 0;
   myX3Py1324JpsiZ = 0;
   myX3Pz1324JpsiZ = 0;
   myX3M1324JpsiZ = 0;
   myX4Px1324JpsiZ = 0;
   myX4Py1324JpsiZ = 0;
   myX4Pz1324JpsiZ = 0;
   myX4M1324JpsiZ = 0;
   my4muVtxCL1423JpsiZ = 0;
   myX5Px1423JpsiZ = 0;
   myX5Py1423JpsiZ = 0;
   myX5Pz1423JpsiZ = 0;
   myX5M1423JpsiZ = 0;
   myX6Px1423JpsiZ = 0;
   myX6Py1423JpsiZ = 0;
   myX6Pz1423JpsiZ = 0;
   myX6M1423JpsiZ = 0;
   // Set branch addresses and branch pointers
   if (!tree) return;
   fChain = tree;
   fCurrent = -1;
   fChain->SetMakeClass(1);

   fChain->SetBranchAddress("TrigRes", &TrigRes, &b_TrigRes);
   fChain->SetBranchAddress("TrigNames", &TrigNames, &b_TrigNames);
   fChain->SetBranchAddress("MatchTriggerNames", &MatchTriggerNames, &b_MatchTriggerNames);
   fChain->SetBranchAddress("L1TrigRes", &L1TrigRes, &b_L1TrigRes);
   fChain->SetBranchAddress("evtNum", &evtNum, &b_evtNum);
   fChain->SetBranchAddress("runNum", &runNum, &b_runNum);
   fChain->SetBranchAddress("lumiNum", &lumiNum, &b_lumiNum);
   fChain->SetBranchAddress("nGoodPrimVtx", &nGoodPrimVtx, &b_nGoodPrimVtx);
   fChain->SetBranchAddress("mybxlumicorr", &mybxlumicorr, &b_f);
   fChain->SetBranchAddress("myrawbxlumi", &myrawbxlumi, &b_f);
   fChain->SetBranchAddress("priVtxX", &priVtxX, &b_f);
   fChain->SetBranchAddress("priVtxY", &priVtxY, &b_f);
   fChain->SetBranchAddress("priVtxZ", &priVtxZ, &b_f);
   fChain->SetBranchAddress("priVtxXE", &priVtxXE, &b_f);
   fChain->SetBranchAddress("priVtxYE", &priVtxYE, &b_f);
   fChain->SetBranchAddress("priVtxZE", &priVtxZE, &b_f);
   fChain->SetBranchAddress("priVtxChiNorm", &priVtxChiNorm, &b_f);
   fChain->SetBranchAddress("priVtxChi", &priVtxChi, &b_f);
   fChain->SetBranchAddress("priVtxCL", &priVtxCL, &b_f);
   fChain->SetBranchAddress("nMu", &nMu, &b_nMu);
   fChain->SetBranchAddress("muPx", &muPx, &b_muPx);
   fChain->SetBranchAddress("muPy", &muPy, &b_muPy);
   fChain->SetBranchAddress("muPz", &muPz, &b_muPz);
   fChain->SetBranchAddress("muD0", &muD0, &b_muD0);
   fChain->SetBranchAddress("muD0E", &muD0E, &b_muD0E);
   fChain->SetBranchAddress("muDz", &muDz, &b_muDz);
   fChain->SetBranchAddress("muChi2", &muChi2, &b_muChi2);
   fChain->SetBranchAddress("muGlChi2", &muGlChi2, &b_muGlChi2);
   fChain->SetBranchAddress("mufHits", &mufHits, &b_mufHits);
   fChain->SetBranchAddress("muFirstBarrel", &muFirstBarrel, &b_muFirstBarrel);
   fChain->SetBranchAddress("muFirstEndCap", &muFirstEndCap, &b_muFirstEndCap);
   fChain->SetBranchAddress("muDzVtx", &muDzVtx, &b_muDzVtx);
   fChain->SetBranchAddress("muDxyVtx", &muDxyVtx, &b_muDxyVtx);
   fChain->SetBranchAddress("muNDF", &muNDF, &b_muNDF);
   fChain->SetBranchAddress("muGlNDF", &muGlNDF, &b_muGlNDF);
   fChain->SetBranchAddress("muPhits", &muPhits, &b_muPhits);
   fChain->SetBranchAddress("muShits", &muShits, &b_muShits);
   fChain->SetBranchAddress("muGlMuHits", &muGlMuHits, &b_muGlMuHits);
   fChain->SetBranchAddress("muType", &muType, &b_muType);
   fChain->SetBranchAddress("muQual", &muQual, &b_muQual);
   fChain->SetBranchAddress("muTrack", &muTrack, &b_muTrack);
   fChain->SetBranchAddress("muCharge", &muCharge, &b_muCharge);
   fChain->SetBranchAddress("muIsoratio", &muIsoratio, &b_muIsoratio);
   fChain->SetBranchAddress("munMatchedSeg", &munMatchedSeg, &b_munMatchedSeg);
   fChain->SetBranchAddress("muIsPatLooseMuon", &muIsPatLooseMuon, &b_muIsPatLooseMuon);
   fChain->SetBranchAddress("muIsPatTightMuon", &muIsPatTightMuon, &b_muIsPatTightMuon);
   fChain->SetBranchAddress("muIsPatSoftMuon", &muIsPatSoftMuon, &b_muIsPatSoftMuon);
   fChain->SetBranchAddress("muIsPatMediumMuon", &muIsPatMediumMuon, &b_muIsPatMediumMuon);
   fChain->SetBranchAddress("muIsPatHybridMuon", &muIsPatHybridMuon, &b_muIsPatHybridMuon);
   fChain->SetBranchAddress("muIsJpsiTrigMatch", &muIsJpsiTrigMatch, &b_muIsJpsiTrigMatch);
   fChain->SetBranchAddress("muIsZTrigMatch", &muIsZTrigMatch, &b_muIsZTrigMatch);
   fChain->SetBranchAddress("muMVAMuonID", &muMVAMuonID, &b_muMVAMuonID);
   fChain->SetBranchAddress("musegmentCompatibility", &musegmentCompatibility, &b_musegmentCompatibility);
   fChain->SetBranchAddress("muUpsVrtxMatch", &muUpsVrtxMatch, &b_muUpsVrtxMatch);
   fChain->SetBranchAddress("muL3TriggerMatch", &muL3TriggerMatch, &b_muL3TriggerMatch);
   fChain->SetBranchAddress("nMyFourMuon", &nMyFourMuon, &b_nMyFourMuon);
   fChain->SetBranchAddress("MyFourMuonTrigMatch", &MyFourMuonTrigMatch, &b_MyFourMuonTrigMatch);
   fChain->SetBranchAddress("MyFourMuonChg", &MyFourMuonChg, &b_MyFourMuonChg);
   fChain->SetBranchAddress("MyFourMuonMass", &MyFourMuonMass, &b_MyFourMuonMass);
   fChain->SetBranchAddress("MyFourMuonMassErr", &MyFourMuonMassErr, &b_MyFourMuonMassErr);
   fChain->SetBranchAddress("MyFourMuonCTau", &MyFourMuonCTau, &b_MyFourMuonCTau);
   fChain->SetBranchAddress("MyFourMuonCTauErr", &MyFourMuonCTauErr, &b_MyFourMuonCTauErr);
   fChain->SetBranchAddress("MyHitBeforeVrtx", &MyHitBeforeVrtx, &b_MyHitBeforeVrtx);
   fChain->SetBranchAddress("MyMissAfterVrtx", &MyMissAfterVrtx, &b_MyMissAfterVrtx);
   fChain->SetBranchAddress("My1234Mass", &My1234Mass, &b_My1234Mass);
   fChain->SetBranchAddress("My1324Mass", &My1324Mass, &b_My1324Mass);
   fChain->SetBranchAddress("My1423Mass", &My1423Mass, &b_My1423Mass);
   fChain->SetBranchAddress("My1234JpsiDisXY", &My1234JpsiDisXY, &b_My1234JpsiDisXY);
   fChain->SetBranchAddress("My1324JpsiDisXY", &My1324JpsiDisXY, &b_My1324JpsiDisXY);
   fChain->SetBranchAddress("My1423JpsiDisXY", &My1423JpsiDisXY, &b_My1423JpsiDisXY);
   fChain->SetBranchAddress("My1234JpsiDisZ", &My1234JpsiDisZ, &b_My1234JpsiDisZ);
   fChain->SetBranchAddress("My1324JpsiDisZ", &My1324JpsiDisZ, &b_My1324JpsiDisZ);
   fChain->SetBranchAddress("My1423JpsiDisZ", &My1423JpsiDisZ, &b_My1423JpsiDisZ);
   fChain->SetBranchAddress("MyJpsi1CTau_Mu12", &MyJpsi1CTau_Mu12, &b_MyJpsi1CTau_Mu12);
   fChain->SetBranchAddress("MyJpsi1CTauErr_Mu12", &MyJpsi1CTauErr_Mu12, &b_MyJpsi1CTauErr_Mu12);
   fChain->SetBranchAddress("MyJpsi1ChiProb_Mu12", &MyJpsi1ChiProb_Mu12, &b_MyJpsi1ChiProb_Mu12);
   fChain->SetBranchAddress("MyJpsi1HitsBeforeMu12", &MyJpsi1HitsBeforeMu12, &b_MyJpsi1HitsBeforeMu12);
   fChain->SetBranchAddress("MyJpsi1MissAfterMu12", &MyJpsi1MissAfterMu12, &b_MyJpsi1MissAfterMu12);
   fChain->SetBranchAddress("MyJpsi2CTau_Mu34", &MyJpsi2CTau_Mu34, &b_MyJpsi2CTau_Mu34);
   fChain->SetBranchAddress("MyJpsi2CTauErr_Mu34", &MyJpsi2CTauErr_Mu34, &b_MyJpsi2CTauErr_Mu34);
   fChain->SetBranchAddress("MyJpsi2ChiProb_Mu34", &MyJpsi2ChiProb_Mu34, &b_MyJpsi2ChiProb_Mu34);
   fChain->SetBranchAddress("MyJpsi2HitsBeforeMu34", &MyJpsi2HitsBeforeMu34, &b_MyJpsi2HitsBeforeMu34);
   fChain->SetBranchAddress("MyJpsi2MissAfterMu34", &MyJpsi2MissAfterMu34, &b_MyJpsi2MissAfterMu34);
   fChain->SetBranchAddress("MyJpsi3CTau_Mu13", &MyJpsi3CTau_Mu13, &b_MyJpsi3CTau_Mu13);
   fChain->SetBranchAddress("MyJpsi3CTauErr_Mu13", &MyJpsi3CTauErr_Mu13, &b_MyJpsi3CTauErr_Mu13);
   fChain->SetBranchAddress("MyJpsi3ChiProb_Mu13", &MyJpsi3ChiProb_Mu13, &b_MyJpsi3ChiProb_Mu13);
   fChain->SetBranchAddress("MyJpsi3HitsBeforeMu13", &MyJpsi3HitsBeforeMu13, &b_MyJpsi3HitsBeforeMu13);
   fChain->SetBranchAddress("MyJpsi3MissAfterMu13", &MyJpsi3MissAfterMu13, &b_MyJpsi3MissAfterMu13);
   fChain->SetBranchAddress("MyJpsi4CTau_Mu24", &MyJpsi4CTau_Mu24, &b_MyJpsi4CTau_Mu24);
   fChain->SetBranchAddress("MyJpsi4CTauErr_Mu24", &MyJpsi4CTauErr_Mu24, &b_MyJpsi4CTauErr_Mu24);
   fChain->SetBranchAddress("MyJpsi4ChiProb_Mu24", &MyJpsi4ChiProb_Mu24, &b_MyJpsi4ChiProb_Mu24);
   fChain->SetBranchAddress("MyJpsi4HitsBeforeMu24", &MyJpsi4HitsBeforeMu24, &b_MyJpsi4HitsBeforeMu24);
   fChain->SetBranchAddress("MyJpsi4MissAfterMu24", &MyJpsi4MissAfterMu24, &b_MyJpsi4MissAfterMu24);
   fChain->SetBranchAddress("MyJpsi5CTau_Mu14", &MyJpsi5CTau_Mu14, &b_MyJpsi5CTau_Mu14);
   fChain->SetBranchAddress("MyJpsi5CTauErr_Mu14", &MyJpsi5CTauErr_Mu14, &b_MyJpsi5CTauErr_Mu14);
   fChain->SetBranchAddress("MyJpsi5ChiProb_Mu14", &MyJpsi5ChiProb_Mu14, &b_MyJpsi5ChiProb_Mu14);
   fChain->SetBranchAddress("MyJpsi5HitsBeforeMu14", &MyJpsi5HitsBeforeMu14, &b_MyJpsi5HitsBeforeMu14);
   fChain->SetBranchAddress("MyJpsi5MissAfterMu14", &MyJpsi5MissAfterMu14, &b_MyJpsi5MissAfterMu14);
   fChain->SetBranchAddress("MyJpsi6CTau_Mu23", &MyJpsi6CTau_Mu23, &b_MyJpsi6CTau_Mu23);
   fChain->SetBranchAddress("MyJpsi6CTauErr_Mu23", &MyJpsi6CTauErr_Mu23, &b_MyJpsi6CTauErr_Mu23);
   fChain->SetBranchAddress("MyJpsi6ChiProb_Mu23", &MyJpsi6ChiProb_Mu23, &b_MyJpsi6ChiProb_Mu23);
   fChain->SetBranchAddress("MyJpsi6HitsBeforeMu23", &MyJpsi6HitsBeforeMu23, &b_MyJpsi6HitsBeforeMu23);
   fChain->SetBranchAddress("MyJpsi6MissAfterMu23", &MyJpsi6MissAfterMu23, &b_MyJpsi6MissAfterMu23);
   fChain->SetBranchAddress("MyJpsi1Mass_Mu12", &MyJpsi1Mass_Mu12, &b_MyJpsi1Mass_Mu12);
   fChain->SetBranchAddress("MyJpsi1MassErr_Mu12", &MyJpsi1MassErr_Mu12, &b_MyJpsi1MassErr_Mu12);
   fChain->SetBranchAddress("MyJpsi2Mass_Mu34", &MyJpsi2Mass_Mu34, &b_MyJpsi2Mass_Mu34);
   fChain->SetBranchAddress("MyJpsi2MassErr_Mu34", &MyJpsi2MassErr_Mu34, &b_MyJpsi2MassErr_Mu34);
   fChain->SetBranchAddress("MyJpsi3Mass_Mu13", &MyJpsi3Mass_Mu13, &b_MyJpsi3Mass_Mu13);
   fChain->SetBranchAddress("MyJpsi3MassErr_Mu13", &MyJpsi3MassErr_Mu13, &b_MyJpsi3MassErr_Mu13);
   fChain->SetBranchAddress("MyJpsi4Mass_Mu24", &MyJpsi4Mass_Mu24, &b_MyJpsi4Mass_Mu24);
   fChain->SetBranchAddress("MyJpsi4MassErr_Mu24", &MyJpsi4MassErr_Mu24, &b_MyJpsi4MassErr_Mu24);
   fChain->SetBranchAddress("MyJpsi5Mass_Mu14", &MyJpsi5Mass_Mu14, &b_MyJpsi5Mass_Mu14);
   fChain->SetBranchAddress("MyJpsi5MassErr_Mu14", &MyJpsi5MassErr_Mu14, &b_MyJpsi5MassErr_Mu14);
   fChain->SetBranchAddress("MyJpsi6Mass_Mu23", &MyJpsi6Mass_Mu23, &b_MyJpsi6Mass_Mu23);
   fChain->SetBranchAddress("MyJpsi6MassErr_Mu23", &MyJpsi6MassErr_Mu23, &b_MyJpsi6MassErr_Mu23);
   fChain->SetBranchAddress("MyFourMuonOverlap12", &MyFourMuonOverlap12, &b_MyFourMuonOverlap12);
   fChain->SetBranchAddress("MyFourMuonOverlap13", &MyFourMuonOverlap13, &b_MyFourMuonOverlap13);
   fChain->SetBranchAddress("MyFourMuonOverlap14", &MyFourMuonOverlap14, &b_MyFourMuonOverlap14);
   fChain->SetBranchAddress("MyFourMuonOverlap23", &MyFourMuonOverlap23, &b_MyFourMuonOverlap23);
   fChain->SetBranchAddress("MyFourMuonOverlap24", &MyFourMuonOverlap24, &b_MyFourMuonOverlap24);
   fChain->SetBranchAddress("MyFourMuonOverlap34", &MyFourMuonOverlap34, &b_MyFourMuonOverlap34);
   fChain->SetBranchAddress("MyFourMuonSharedSeg12", &MyFourMuonSharedSeg12, &b_MyFourMuonSharedSeg12);
   fChain->SetBranchAddress("MyFourMuonSharedSeg13", &MyFourMuonSharedSeg13, &b_MyFourMuonSharedSeg13);
   fChain->SetBranchAddress("MyFourMuonSharedSeg14", &MyFourMuonSharedSeg14, &b_MyFourMuonSharedSeg14);
   fChain->SetBranchAddress("MyFourMuonSharedSeg23", &MyFourMuonSharedSeg23, &b_MyFourMuonSharedSeg23);
   fChain->SetBranchAddress("MyFourMuonSharedSeg24", &MyFourMuonSharedSeg24, &b_MyFourMuonSharedSeg24);
   fChain->SetBranchAddress("MyFourMuonSharedSeg34", &MyFourMuonSharedSeg34, &b_MyFourMuonSharedSeg34);
   fChain->SetBranchAddress("MyFourMuonVtxCL", &MyFourMuonVtxCL, &b_MyFourMuonVtxCL);
   fChain->SetBranchAddress("MyFourMuonVtxC2", &MyFourMuonVtxC2, &b_MyFourMuonVtxC2);
   fChain->SetBranchAddress("MyFourMuonPx", &MyFourMuonPx, &b_MyFourMuonPx);
   fChain->SetBranchAddress("MyFourMuonPy", &MyFourMuonPy, &b_MyFourMuonPy);
   fChain->SetBranchAddress("MyFourMuonPz", &MyFourMuonPz, &b_MyFourMuonPz);
   fChain->SetBranchAddress("MyFourMuonDecayVtxX", &MyFourMuonDecayVtxX, &b_MyFourMuonDecayVtxX);
   fChain->SetBranchAddress("MyFourMuonDecayVtxY", &MyFourMuonDecayVtxY, &b_MyFourMuonDecayVtxY);
   fChain->SetBranchAddress("MyFourMuonDecayVtxZ", &MyFourMuonDecayVtxZ, &b_MyFourMuonDecayVtxZ);
   fChain->SetBranchAddress("MyFourMuonDecayVtxXE", &MyFourMuonDecayVtxXE, &b_MyFourMuonDecayVtxXE);
   fChain->SetBranchAddress("MyFourMuonDecayVtxYE", &MyFourMuonDecayVtxYE, &b_MyFourMuonDecayVtxYE);
   fChain->SetBranchAddress("MyFourMuonDecayVtxZE", &MyFourMuonDecayVtxZE, &b_MyFourMuonDecayVtxZE);
   fChain->SetBranchAddress("MyFourMuonMu1Idx", &MyFourMuonMu1Idx, &b_MyFourMuonMu1Idx);
   fChain->SetBranchAddress("MyFourMuonMu2Idx", &MyFourMuonMu2Idx, &b_MyFourMuonMu2Idx);
   fChain->SetBranchAddress("MyFourMuonMu2Px", &MyFourMuonMu2Px, &b_MyFourMuonMu2Px);
   fChain->SetBranchAddress("MyFourMuonMu2Py", &MyFourMuonMu2Py, &b_MyFourMuonMu2Py);
   fChain->SetBranchAddress("MyFourMuonMu2Pz", &MyFourMuonMu2Pz, &b_MyFourMuonMu2Pz);
   fChain->SetBranchAddress("MyFourMuonMu1Px", &MyFourMuonMu1Px, &b_MyFourMuonMu1Px);
   fChain->SetBranchAddress("MyFourMuonMu1Py", &MyFourMuonMu1Py, &b_MyFourMuonMu1Py);
   fChain->SetBranchAddress("MyFourMuonMu1Pz", &MyFourMuonMu1Pz, &b_MyFourMuonMu1Pz);
   fChain->SetBranchAddress("MyFourMuonMu2fChi2", &MyFourMuonMu2fChi2, &b_MyFourMuonMu2fChi2);
   fChain->SetBranchAddress("MyFourMuonMu2fNDF", &MyFourMuonMu2fNDF, &b_MyFourMuonMu2fNDF);
   fChain->SetBranchAddress("MyFourMuonMu1fChi2", &MyFourMuonMu1fChi2, &b_MyFourMuonMu1fChi2);
   fChain->SetBranchAddress("MyFourMuonMu1fNDF", &MyFourMuonMu1fNDF, &b_MyFourMuonMu1fNDF);
   fChain->SetBranchAddress("MyFourMuoncosAlpha", &MyFourMuoncosAlpha, &b_MyFourMuoncosAlpha);
   fChain->SetBranchAddress("MyFourMuonFLSig", &MyFourMuonFLSig, &b_MyFourMuonFLSig);
   fChain->SetBranchAddress("MyFourMuonrVtxMag2D", &MyFourMuonrVtxMag2D, &b_MyFourMuonrVtxMag2D);
   fChain->SetBranchAddress("MyFourMuonsigmaRvtxMag2D", &MyFourMuonsigmaRvtxMag2D, &b_MyFourMuonsigmaRvtxMag2D);
   fChain->SetBranchAddress("MyFourMuonTrkIsoOverFourMuSumpt", &MyFourMuonTrkIsoOverFourMuSumpt, &b_MyFourMuonTrkIsoOverFourMuSumpt);
   fChain->SetBranchAddress("MyFourMuonTrkIsoOverFourMuVectpt", &MyFourMuonTrkIsoOverFourMuVectpt, &b_MyFourMuonTrkIsoOverFourMuVectpt);
   fChain->SetBranchAddress("MyFourMuonMu3fNDF", &MyFourMuonMu3fNDF, &b_MyFourMuonMu3fNDF);
   fChain->SetBranchAddress("MyFourMuonMu3Idx", &MyFourMuonMu3Idx, &b_MyFourMuonMu3Idx);
   fChain->SetBranchAddress("MyFourMuonMu3Px", &MyFourMuonMu3Px, &b_MyFourMuonMu3Px);
   fChain->SetBranchAddress("MyFourMuonMu3Py", &MyFourMuonMu3Py, &b_MyFourMuonMu3Py);
   fChain->SetBranchAddress("MyFourMuonMu3Pz", &MyFourMuonMu3Pz, &b_MyFourMuonMu3Pz);
   fChain->SetBranchAddress("MyFourMuonMu3fChi2", &MyFourMuonMu3fChi2, &b_MyFourMuonMu3fChi2);
   fChain->SetBranchAddress("MyFourMuonMu4fNDF", &MyFourMuonMu4fNDF, &b_MyFourMuonMu4fNDF);
   fChain->SetBranchAddress("MyFourMuonMu4Idx", &MyFourMuonMu4Idx, &b_MyFourMuonMu4Idx);
   fChain->SetBranchAddress("MyFourMuonMu4Px", &MyFourMuonMu4Px, &b_MyFourMuonMu4Px);
   fChain->SetBranchAddress("MyFourMuonMu4Py", &MyFourMuonMu4Py, &b_MyFourMuonMu4Py);
   fChain->SetBranchAddress("MyFourMuonMu4Pz", &MyFourMuonMu4Pz, &b_MyFourMuonMu4Pz);
   fChain->SetBranchAddress("MyFourMuonMu4fChi2", &MyFourMuonMu4fChi2, &b_MyFourMuonMu4fChi2);
   fChain->SetBranchAddress("mymass1234JpsiZ", &mymass1234JpsiZ, &b_mymass1234JpsiZ);
   fChain->SetBranchAddress("mymass1324JpsiZ", &mymass1324JpsiZ, &b_mymass1324JpsiZ);
   fChain->SetBranchAddress("mymass1423JpsiZ", &mymass1423JpsiZ, &b_mymass1423JpsiZ);
   fChain->SetBranchAddress("myX1JpsiZChiProb", &myX1JpsiZChiProb, &b_myX1JpsiZChiProb);
   fChain->SetBranchAddress("myX2JpsiZChiProb", &myX2JpsiZChiProb, &b_myX2JpsiZChiProb);
   fChain->SetBranchAddress("myX3JpsiZChiProb", &myX3JpsiZChiProb, &b_myX3JpsiZChiProb);
   fChain->SetBranchAddress("myX4JpsiZChiProb", &myX4JpsiZChiProb, &b_myX4JpsiZChiProb);
   fChain->SetBranchAddress("myX5JpsiZChiProb", &myX5JpsiZChiProb, &b_myX5JpsiZChiProb);
   fChain->SetBranchAddress("myX6JpsiZChiProb", &myX6JpsiZChiProb, &b_myX6JpsiZChiProb);
   fChain->SetBranchAddress("my4muVtxCL1234JpsiZ", &my4muVtxCL1234JpsiZ, &b_my4muVtxCL1234JpsiZ);
   fChain->SetBranchAddress("myX1Px1234JpsiZ", &myX1Px1234JpsiZ, &b_myX1Px1234JpsiZ);
   fChain->SetBranchAddress("myX1Py1234JpsiZ", &myX1Py1234JpsiZ, &b_myX1Py1234JpsiZ);
   fChain->SetBranchAddress("myX1Pz1234JpsiZ", &myX1Pz1234JpsiZ, &b_myX1Pz1234JpsiZ);
   fChain->SetBranchAddress("myX1M1234JpsiZ", &myX1M1234JpsiZ, &b_myX1M1234JpsiZ);
   fChain->SetBranchAddress("myX2Px1234JpsiZ", &myX2Px1234JpsiZ, &b_myX2Px1234JpsiZ);
   fChain->SetBranchAddress("myX2Py1234JpsiZ", &myX2Py1234JpsiZ, &b_myX2Py1234JpsiZ);
   fChain->SetBranchAddress("myX2Pz1234JpsiZ", &myX2Pz1234JpsiZ, &b_myX2Pz1234JpsiZ);
   fChain->SetBranchAddress("myX2M1234JpsiZ", &myX2M1234JpsiZ, &b_myX2M1234JpsiZ);
   fChain->SetBranchAddress("my4muVtxCL1324JpsiZ", &my4muVtxCL1324JpsiZ, &b_my4muVtxCL1324JpsiZ);
   fChain->SetBranchAddress("myX3Px1324JpsiZ", &myX3Px1324JpsiZ, &b_myX3Px1324JpsiZ);
   fChain->SetBranchAddress("myX3Py1324JpsiZ", &myX3Py1324JpsiZ, &b_myX3Py1324JpsiZ);
   fChain->SetBranchAddress("myX3Pz1324JpsiZ", &myX3Pz1324JpsiZ, &b_myX3Pz1324JpsiZ);
   fChain->SetBranchAddress("myX3M1324JpsiZ", &myX3M1324JpsiZ, &b_myX3M1324JpsiZ);
   fChain->SetBranchAddress("myX4Px1324JpsiZ", &myX4Px1324JpsiZ, &b_myX4Px1324JpsiZ);
   fChain->SetBranchAddress("myX4Py1324JpsiZ", &myX4Py1324JpsiZ, &b_myX4Py1324JpsiZ);
   fChain->SetBranchAddress("myX4Pz1324JpsiZ", &myX4Pz1324JpsiZ, &b_myX4Pz1324JpsiZ);
   fChain->SetBranchAddress("myX4M1324JpsiZ", &myX4M1324JpsiZ, &b_myX4M1324JpsiZ);
   fChain->SetBranchAddress("my4muVtxCL1423JpsiZ", &my4muVtxCL1423JpsiZ, &b_my4muVtxCL1423JpsiZ);
   fChain->SetBranchAddress("myX5Px1423JpsiZ", &myX5Px1423JpsiZ, &b_myX5Px1423JpsiZ);
   fChain->SetBranchAddress("myX5Py1423JpsiZ", &myX5Py1423JpsiZ, &b_myX5Py1423JpsiZ);
   fChain->SetBranchAddress("myX5Pz1423JpsiZ", &myX5Pz1423JpsiZ, &b_myX5Pz1423JpsiZ);
   fChain->SetBranchAddress("myX5M1423JpsiZ", &myX5M1423JpsiZ, &b_myX5M1423JpsiZ);
   fChain->SetBranchAddress("myX6Px1423JpsiZ", &myX6Px1423JpsiZ, &b_myX6Px1423JpsiZ);
   fChain->SetBranchAddress("myX6Py1423JpsiZ", &myX6Py1423JpsiZ, &b_myX6Py1423JpsiZ);
   fChain->SetBranchAddress("myX6Pz1423JpsiZ", &myX6Pz1423JpsiZ, &b_myX6Pz1423JpsiZ);
   fChain->SetBranchAddress("myX6M1423JpsiZ", &myX6M1423JpsiZ, &b_myX6M1423JpsiZ);
   Notify();
}

Bool_t myntuple::Notify()
{
   // The Notify() function is called when a new file is opened. This
   // can be either for a new TTree in a TChain or when when a new TTree
   // is started when using PROOF. It is normally not necessary to make changes
   // to the generated code, but the routine can be extended by the
   // user if needed. The return value is currently not used.

   return kTRUE;
}

void myntuple::Show(Long64_t entry)
{
// Print contents of entry.
// If entry is not specified, print current entry
   if (!fChain) return;
   fChain->Show(entry);
}
Int_t myntuple::Cut(Long64_t entry)
{
// This function may be called from Loop.
// returns  1 if entry is accepted.
// returns -1 otherwise.
   return 1;
}
#endif // #ifdef myntuple_cxx
