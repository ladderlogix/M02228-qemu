# MSPM0L2228 SoC and boards
arm_ss = ss.source_set()
arm_ss.add(when: 'CONFIG_MSPM0L2228', if_true: files(
  'mspm0l2228_soc.c',
  'lp_mspm0l2228.c'
))
hw_arch += {'arm': arm_ss}
