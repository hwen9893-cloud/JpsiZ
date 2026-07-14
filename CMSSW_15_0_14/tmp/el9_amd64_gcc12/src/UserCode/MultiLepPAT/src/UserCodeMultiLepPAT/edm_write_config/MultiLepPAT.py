import FWCore.ParameterSet.Config as cms

def MultiLepPAT(*args, **kwargs):
  mod = cms.EDAnalyzer('MultiLepPAT',
    mightGet = cms.optional.untracked.vstring
  )
  for a in args:
    mod.update_(a)
  mod.update_(kwargs)
  return mod
