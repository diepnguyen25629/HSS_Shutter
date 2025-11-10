Project{name:'HSS-DEMO-TEST-HARDWARE'}
BaudRate{Bauds:115200}

Section{name:'DRV8316_CONTROL'}
DoubleButton{nameLeft: 'Unlock',nameRight: 'Lock',commandLeft:100, commandRight: 101}

Section{name:'DRV8316_STATUS_REG'}
DoubleButton{nameLeft: 'R_STT_1',nameRight: 'R_STT_2',commandLeft:102, commandRight: 103}

Section{name:'DRV8316_IC_CONTROL_REG'}
DoubleButton{nameLeft: 'R_CR_2',nameRight: 'W_CR_2',commandLeft:104, commandRight: 105}
DoubleButton{nameLeft: 'R_CR_5',nameRight: 'W_CR_5',commandLeft:106, commandRight: 107}
DoubleButton{nameLeft: 'R_CR_10',nameRight: 'W_CR_10',commandLeft:108, commandRight: 109}

Section{name:'CONTROL PANEL'}
DoubleButton{nameLeft: 'Enable',nameRight: 'Disable',commandLeft:110, commandRight: 111}

Section{name:'PWM'}
DoubleButton{nameLeft: 'Phase_A',nameRight: 'Phase_B',commandLeft:112, commandRight: 113}
DoubleButton{nameLeft: 'Phase_C',nameRight: 'ABC',commandLeft:114, commandRight: 115}

Section{name:'Oscilloscope'}
Plot{name:'Adc_A', color:'yellow',channel:0,scale: 0.1, offset: 600}
Plot{name:'Adc_B', color:'cyan',channel:1,scale: 0.1, offset: 600}
Plot{name:'Hall_A', color:'blue',channel:2,scale: 0.1, offset: 300}
Plot{name:'Hall_B', color:'magenta',channel:3,scale: 0.1, offset: 300}
Plot{name:'Hall_C', color:'red',channel:4,scale: 0.1, offset: 300}