[33mcommit b2f1d26816720bf7424c282a0cc8bfaa2caab7d8[m[33m ([m[1;36mHEAD[m[33m -> [m[1;32mmain[m[33m)[m
Author: hefanye <2914671067@qq.com>
Date:   Fri Nov 28 13:11:10 2025 +0800

    ```
    feat(core): 添加编码器、按键、电源参数等外设驱动与逻辑控制
    
    - 新增编码器计数处理，支持电压/电流设定值调节
    - 修改按键扫描逻辑，去除冗余电源开关功能，优化模式切换
    - 更新电源采样参数配置，修正分压比与放大倍数
    - 添加电源效率计算逻辑，实时更新系统效率
    - 引入OLED显示屏驱动及相关图形绘制接口
    - 集成PID控制算法用于电压/电流闭环调节
    - 添加过压/过流保护机制，提升系统安全性
    - 初始化TIM1 PWM输出功能，用于功率调节控制
    - 优化ADC采样流程，加入中值滤波与滑动平均滤波
    - 调整引脚定义及中断回调处理，适配硬件变更
    ```

[33mcommit 009fe83966807d812c8cbba1fe7d139571749cf2[m[33m ([m[1;31morigin/main[m[33m, [m[1;31morigin/HEAD[m[33m)[m
Author: hefanye <2914671067@qq.com>
Date:   Sat Nov 15 16:58:28 2025 +0800

    build(config): 添加 .clangd 配置文件以优化编译和诊断设置
    
    新增 `.clangd` 文件用于配置编译选项与诊断抑制规则，
    包括禁用隐式整型转换警告、未使用头文件警告等，
    并指定编译数据库路径为 `build/Debug`。

[33mcommit 58d5426699a1b9b9dedfc0767b0f65d8bd1301fc[m
Author: hefanye <2914671067@qq.com>
Date:   Fri Nov 14 23:39:18 2025 +0800

    Initial commit
