# MSPM0 UART
arm_ss = ss.source_set()
arm_ss.add(when: 'CONFIG_MSPM0', if_true: files('mspm0_uart.c'))
hw_arch += {'arm': arm_ss}
