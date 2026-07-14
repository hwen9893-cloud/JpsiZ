from WMCore.Configuration import Configuration
config = Configuration()

config.section_('General')
config.General.transferOutputs = True
config.General.requestName = 'RUN3MINI_2024NAME_IOV_STREAM'

config.section_('JobType')
config.JobType.psetName = '../../runMultiLepPAT_dataRun3_miniAOD.py'
config.JobType.pluginName = 'Analysis'
config.JobType.outputFiles = ['mymultilep.root']
config.JobType.allowUndistributedCMSSW = True

config.section_('Data')
config.Data.inputDataset = '/STREAM/Run2024NAME-IOV/MINIAOD'
config.Data.inputDBS = 'global'
config.Data.unitsPerJob = 50
config.Data.splitting = 'LumiBased'
config.Data.lumiMask = 'https://cms-service-dqmdc.web.cern.ch/CAF/certification/Collisions24/Cert_Collisions2024_378981_386951_Golden.json'
config.Data.outLFNDirBase = '/store/user/hwen/miniAOD_hwen/MINI2024/2024NAME_IOV/STREAM'
config.Data.outputDatasetTag = 'RUN3MINI_2024NAME_IOV_STREAM'

config.section_('User')
config.section_('Site')
config.Site.storageSite = 'T3_CH_CERNBOX'
