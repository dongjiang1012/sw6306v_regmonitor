/**************************SW6306 寄存器地址定义*******************************/
//命名规则：固定前缀(SW6306)_状态(ST)/控制(CT)+寄存器(RG)_(功能描述)
#define SW6306_STRG_REV                 0x01U//版本号
#define SW6306_STRG_VBUS_CHG            0x0EU//充电电压状态
#define SW6306_STRG_QCSTAT              0x0FU//充放电快充与种类指示
#define SW6306_STRG_BUSILIM_CHG         0x10U//充电时接口端实时限流值
#define SW6306_STRG_BATILIM_CHG         0x11U//充电时电池端实时限流值
#define SW6306_STRG_MODE                0x12U//模式与状态指示
#define SW6306_STRG_NOLOAD              0x13U//端口空载指示
#define SW6306_STRG_DISPLAY             0x14U//LED与显示状态指示
#define SW6306_STRG_FAULT0              0x15U//事件指示
#define SW6306_STRG_SYS_STAT            0x18U//系统状态指示
#define SW6306_STRG_TYPEC               0x19U//Type-C口状态
#define SW6306_STRG_NTC_CURR            0x1AU//NTC电流指示
#define SW6306_STRG_TYPEA_QCIN          0x1CU//A口存在与快充电压挡位
#define SW6306_STRG_PORT_STA            0x1DU//端口状态指示

#define SW6306_CTRG_CLICK               0x20U//短按键事件触发（不会与外部按键形成双击，可用于保持唤醒）
#define SW6306_CTRG_DISCHG_OFF          0x21U//关闭放电
#define SW6306_CTRG_PORTEVT             0x22U//端口事件触发
#define SW6306_CTRG_LPSET               0x23U//低功耗设置（必须写0x01关闭低功耗以写入除0x21~0x24的寄存器）
#define SW6306_CTRG_WREN                0x24U//写寄存器使能与高位地址
#define SW6306_CTRG_INT_EN              0x25U//中断源使能
#define SW6306_CTRG_MODE                0x28U//模式设置
#define SW6306_CTRG_IOCTL               0x29U//IO0与IRQ脚模式控制

#define SW6306_STRG_FAULT1              0x2AU//异常事件指示0
#define SW6306_STRG_FAULT2              0x2BU//异常事件指示1
#define SW6306_STRG_FAULT3              0x2CU//异常事件指示2

#define SW6306_CTRG_CCDRV               0x2DU//CC驱动控制
#define SW6306_CTRG_PD_CMD              0x2EU//发送PD指令
#define SW6306_CTRG_UFCS_CMD            0x2FU//发送UFCS指令

#define SW6306_CTRG_ADC_SET             0x30U//ADC通道选择
#define SW6306_STRG_ADCL                0x31U//ADC数据低8位（设置完ADC通道后可立即读取）
#define SW6306_STRG_ADCH                0x32U//ADC数据高4位（可以从0x31连续读2byte）

#define SW6306_CTRG_FORCECTL            0x40U//强制控制使能
#define SW6306_CTRG_DCHG_VBUSL          0x41U//输出电压低8位
#define SW6306_CTRG_DCHG_VBUSH          0x42U//输出电压高4位
#define SW6306_CTRG_DCHG_IBUS           0x43U//输出端口限流
#define SW6306_CTRG_DCHG_IBAT           0x44U//输出电池限流
#define SW6306_CTRG_PISET               0x45U//输入功率
#define SW6306_CTRG_CHG_VBATL           0x46U//充电电压低8位
#define SW6306_CTRG_CHG_VBATH           0x47U//充电电压高4位
#define SW6306_CTRG_CHG_VHOLD           0x48U//充电欠压门限
#define SW6306_CTRG_CHG_IBUS            0x49U//充电端口限流
#define SW6306_CTRG_CHG_IBAT            0x4AU//充电电池限流
#define SW6306_CTRG_DISPLAY             0x4BU//灯显控制
#define SW6306_CTRG_WLSS_SET            0x4CU//无线充模式电压设置
#define SW6306_CTRG_POSET               0x4FU//输出功率

#define SW6306_CTRG_QCIN                0x50U//输入快充控制

#define SW6306_STRG_POMAX               0x51U//放电最大功率
#define SW6306_STRG_PIMAX               0x52U//充电最大功率

#define SW6306_CTRG_GAUGE_MCAPL         0x86U//库仑计最大容量低8位
#define SW6306_CTRG_GAUGE_MCAPH         0x87U//库仑计最大容量高4位
#define SW6306_CTRG_CURR_CAPL           0x88U//库仑计当前容量低8位
#define SW6306_CTRG_CURR_CAPM           0x89U//库仑计当前容量中8位
#define SW6306_CTRG_CURR_CAPH           0x8AU//库仑计当前容量高8位（可以从0x88连续读3byte）
#define SW6306_STRG_BATLVL_NOW          0x8BU//库仑计当前电量（百分比单位）
#define SW6306_STRG_BATLVL_AVAIL        0x8CU//库仑计可用电量（百分比单位）
#define SW6306_STRG_BATLVL_SMOOTH       0x94U//均匀化处理后的电量（百分比单位）（用途不明）
#define SW6306_STRG_BATLVL_DISPLAY      0x99U//显示电量（百分比单位）
#define SW6306_STRG_LEARN               0xA2U//容量学习状态指示

//外部系统区，使能后在此处实时更新电流值，使库仑计可以统计其他电路的电流，以便计算电池电量
#define SW6306_CTRG_EXTSYS_STA          0xA4U//外部系统状态标志
#define SW6306_CTRG_EXTSYS_IBATL        0xA5U//外部系统电池电流低8位
#define SW6306_CTRG_EXTSYS_IBATH        0xA6U//外部系统电池电流高4位
#define SW6306_CTRG_EXTSYS_ILIMBUS      0xA9U//外部系统端口输入限流
#define SW6306_CTRG_EXTSYS_ILIMBAT      0xAAU//外部系统电池限流
#define SW6306_CTRG_EXTSYS_IBUSL        0xABU//外部系统端口电流低8位
#define SW6306_CTRG_EXTSYS_IBUSH        0xACU//外部系统端口电流高4位

//0x100~0x1FF区，全为控制寄存器
#define SW6306_CTRG_DCHG0               0x100U//放电配置0
#define SW6306_CTRG_DCHG1               0x101U//放电配置1
#define SW6306_CTRG_DCHG2               0x102U//放电配置2
#define SW6306_CTRG_DCHG3               0x103U//放电配置3
#define SW6306_CTRG_DCHG4               0x104U//放电配置4
#define SW6306_CTRG_DCHG5               0x106U//放电配置5

#define SW6306_CTRG_CHG0                0x107U//充电配置0
#define SW6306_CTRG_CHG1                0x108U//充电配置1
#define SW6306_CTRG_CHG2                0x109U//充电配置2
#define SW6306_CTRG_CHG3                0x10AU//充电配置3
#define SW6306_CTRG_CHG4                0x10BU//充电配置4
#define SW6306_CTRG_CHG5                0x10CU//充电配置5
#define SW6306_CTRG_CHG6                0x10DU//充电配置6
#define SW6306_CTRG_CHG7                0x10EU//充电配置7
#define SW6306_CTRG_CHG8                0x10FU//充电配置8
#define SW6306_CTRG_CHG9                0x110U//充电配置9
#define SW6306_CTRG_CHG10               0x111U//充电配置10
#define SW6306_CTRG_CHG11               0x112U//充电配置11
#define SW6306_CTRG_CHG12               0x113U//充电配置12

#define SW6306_CTRG_DCDC0               0x114U//BUCK-BOOST变换器设置0
#define SW6306_CTRG_DCDC1               0x115U//BUCK-BOOST变换器设置1
#define SW6306_CTRG_DCDC2               0x116U//BUCK-BOOST变换器设置2

#define SW6306_CTRG_INDET0              0x117U//插拔检测设置0
#define SW6306_CTRG_INDET1              0x118U//插拔检测设置1
#define SW6306_CTRG_INDET2              0x119U//插拔检测设置2
#define SW6306_CTRG_INDET3              0x11AU//插拔检测设置3
#define SW6306_CTRG_INDET4              0x11BU//插拔检测设置4
#define SW6306_CTRG_INDET5              0x11DU//插拔检测设置5

#define SW6306_CTRG_MODEWLSS            0x11EU//无线充场景配置

#define SW6306_CTRG_PORTQC              0x11FU//端口快充配置
#define SW6306_CTRG_VCHG                0x120U//输入电压配置
#define SW6306_CTRG_P_DPDM0             0x122U//DPDM协议设置0
#define SW6306_CTRG_P_DPDM1             0x123U//DPDM协议设置1
#define SW6306_CTRG_P_DPDM2             0x124U//DPDM协议设置2
#define SW6306_CTRG_P_DPDM3             0x12AU//DPDM协议设置3
#define SW6306_CTRG_P_DPDM4             0x12BU//DPDM协议设置4
#define SW6306_CTRG_P_DPDM5             0x12CU//DPDM协议设置5

#define SW6306_CTRG_P_UFCS              0x12DU//UFCS协议设置
#define SW6306_CTRG_C_UFCS0             0x12EU//UFCS电流设置0
#define SW6306_CTRG_C_UFCS1             0x12FU//UFCS电流设置1
#define SW6306_CTRG_C_UFCS2             0x130U//UFCS电流设置2

#define SW6306_CTRG_TYPEC1              0x132U//C1 Type C设置
#define SW6306_CTRG_PD0                 0x133U//PD协议设置0
#define SW6306_CTRG_PD1                 0x134U//PD协议设置1
#define SW6306_CTRG_PD2                 0x135U//PD协议设置2
#define SW6306_CTRG_PD3                 0x136U//PD协议设置3
#define SW6306_CTRG_PD4                 0x137U//PD协议设置4
#define SW6306_CTRG_PD5                 0x138U//PD协议设置5
#define SW6306_CTRG_PD6                 0x139U//PD协议设置6
#define SW6306_CTRG_PD7                 0x13AU//PD协议设置7
#define SW6306_CTRG_PD8                 0x13BU//PD协议设置8
#define SW6306_CTRG_PD9                 0x13CU//PD协议设置9
#define SW6306_CTRG_PD10                0x13DU//PD协议设置10
#define SW6306_CTRG_PD11                0x13EU//PD协议设置11
#define SW6306_CTRG_PPS0                0x13FU//PPS电流设置0
#define SW6306_CTRG_PPS1                0x140U//PPS电流设置1
#define SW6306_CTRG_PPS2                0x141U//PPS电流设置2
#define SW6306_CTRG_PPS3                0x142U//PPS电流设置3
#define SW6306_CTRG_PD_VIDL             0x143U//PD VID低8位
#define SW6306_CTRG_PD_VIDH             0x144U//PD VID高8位
#define SW6306_CTRG_PD_BCDL             0x145U//PD BCD低8位
#define SW6306_CTRG_PD_BCDH             0x146U//PD BCD高8位
#define SW6306_CTRG_PD_PIDL             0x147U//PD PID低8位
#define SW6306_CTRG_PD_PIDH             0x148U//PD PID高8位
#define SW6306_CTRG_PD_SVIDL            0x149U//PD SVID低8位
#define SW6306_CTRG_PD_SVIDH            0x14AU//PD SVID高8位
#define SW6306_CTRG_TYPEC2              0x14BU//C2 Type C设置

#define SW6306_CTRG_DISPLAY             0x14DU//显示设置

#define SW6306_CTRG_GAUGE0              0x14EU//库仑计设置0
#define SW6306_CTRG_GAUGE1              0x14FU//库仑计设置1

#define SW6306_CTRG_KEY0                0x150U//按键设置0
#define SW6306_CTRG_KEY1                0x151U//按键设置1

#define SW6306_CTRG_IPPS                0x153U//PPS电流偏移设置

#define SW6306_CTRG_FAULT1              0x154U//异常/保护使能1
#define SW6306_CTRG_FAULT2              0x155U//异常/保护使能2
#define SW6306_CTRG_FAULT3              0x156U//异常/保护使能3

#define SW6306_CTRG_LREGSET             0x1FFU//写0切换低位寄存器地址




/**************************ADC 通道与分辨率*******************************/
#define SW6306_ADC_CH_VBUS      0x00U   // 输入/输出电压
#define SW6306_ADC_CH_IBUS      0x01U   // IBUS 电流
#define SW6306_ADC_CH_VBAT      0x02U   // 电池电压
#define SW6306_ADC_CH_IBAT      0x03U   // IBAT 电流

#define SW6306_ADC_RES_VBUS_MV  8U      // mV/LSB
#define SW6306_ADC_RES_IBUS_MA 4U      // mA/LSB
#define SW6306_ADC_RES_VBAT_MV 7U      // mV/LSB
#define SW6306_ADC_RES_IBAT_MA 5U      // mA/LSB
