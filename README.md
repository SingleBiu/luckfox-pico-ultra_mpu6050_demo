接线
adb shell连接开发板后输入luckfox-config配置好I2C的第一个选项 ，速度设置为100000
将编译好的level 使用adb push ./level / 命令发送到开发板上，并使用chmod 777 level命令将文件变成可执行  
./level运行代码  
