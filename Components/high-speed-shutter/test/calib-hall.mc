Project{name:'HSS-DEMO-CALIB-HALL'}
BaudRate{Bauds:115200}
Log{name:'hall_50ms.log'}


Section{name:'CONTROL'}
DoubleButton{nameLeft: 'Enable',nameRight: 'Disable',commandLeft:100, commandRight: 101}
DoubleButton{nameLeft: 'Start',nameRight: 'Stop',commandLeft:102, commandRight: 103}
Button{name: 'CALIB' ,command:105}

Section{name:'Signal'}
Plot{name:'iA', color:'yellow',channel:0,scale: 0.1, offset: 800}
Plot{name:'iB', color:'cyan',channel:1,scale: 0.1, offset: 800}
Plot{name:'Hall_A', color:'blue',channel:2,scale: 0.1, offset: 400}
Plot{name:'Hall_B', color:'magenta',channel:3,scale: 0.1, offset: 400}
Plot{name:'Hall_C', color:'red',channel:4,scale: 0.1, offset: 400}
Plot{name:'The_Alpha', color:'green',channel:5,scale: 0.01, offset: 200}
Plot{name:'The_Beta', color:'orange',channel:6,scale: 0.01, offset: 200}
Plot{name:'Theta', color:'pink',channel:7,scale: 0.1, offset: 50}
