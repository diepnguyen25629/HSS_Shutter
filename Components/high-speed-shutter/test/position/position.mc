Project{name:'HSS-DEMO-TEST-POSITION'}
BaudRate{Bauds:115200}

Section{name:'CONTROL'}
DoubleButton{nameLeft: 'Enable',nameRight: 'Disable',commandLeft:100, commandRight: 101}
DoubleButton{nameLeft: 'Start',nameRight: 'Stop',commandLeft:102, commandRight: 103}
IntField{name:'Position', min: -10000, max: 10000, readonly:false, command: 104}

Section{name:'PD'}
IntField{name:'KP', min: 0, max: 100000, readonly:false, command: 106}
IntField{name:'KD', min: 0, max: 100000, readonly:false, command: 107}
IntField{name:'KI', min: 0, max: 100000, readonly:false, command: 108}

Section{name:'Profile'}
IntField{name:'A', min: 0, max: 10000, readonly:false, command: 109}
IntField{name:'V', min: 0, max: 10000, readonly:false, command: 110}
Button{name: 'SQUARE' ,command:111}
Button{name: 'LOG' ,command:112}

Section{name:'Signal'}
Plot{name:'SetPos', color:'yellow',channel:0,scale: 0.3, offset: 0}
Plot{name:'Pos', color:'cyan',channel:1,scale: 0.3, offset: 0}
Plot{name:'SetTorque', color:'blue',channel:2,scale: 0.1, offset: 400}
Plot{name:'D_Term', color:'magenta',channel:3,scale: 0.1, offset: 400}

Log{name:'ShutterData.log'}
