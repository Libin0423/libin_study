# Linux下第一个驱动步骤记录



1. 安装编译工具
   
   ```bash
   sudo apt-get install build-essential linux-headers-$(uname -r)
   ```
   
   - build-essential:Ubuntu系统中预安装的软件包，包含了常用的编译工具；例如gcc、g++、make、dpkg-dev等，可以用于编译和构建软件。
   
   - $(uname -r):获取当前内核版本号
   
   - linux-headers-$(uname -r):Ubuntu系统中用于安装当前内核版本的头文件的软件包。头文件包含了内核的函数原型、宏定义、结构体定义等信息；可用于编译内核模块和驱动程序。
     
     <img src="file:///C:/Users/libin/Pictures/Typedown/74b82843-edb4-439c-81bc-e69d417d660d.png" title="" alt="74b82843-edb4-439c-81bc-e69d417d660d" style="zoom:80%;">

2. samba服务安装和配置
   目的是为了让本地电脑和虚拟机文件共享
   安装
   
   ```bash
   sudo apt install samba
   ```
   
   <img src="file:///C:/Users/libin/Pictures/Typedown/65e41185-8baa-4c83-8030-2be59f8368b5.png" title="" alt="65e41185-8baa-4c83-8030-2be59f8368b5" style="zoom:80%;">
   
   配置samba用户和密码
   
   <img src="file:///C:/Users/libin/Pictures/Typedown/7438deef-a69f-40b5-8a8d-e7e26c66fcf5.png" title="" alt="7438deef-a69f-40b5-8a8d-e7e26c66fcf5" style="zoom:80%;">
   
   配置smb.conf文件；在文件末尾添加一下信息
   
   <img title="" src="file:///C:/Users/libin/Pictures/Typedown/521c87fb-09a3-4a6c-95ae-d7be265b724f.png" alt="521c87fb-09a3-4a6c-95ae-d7be265b724f" style="zoom:80%;">
   
   重启samba服务
   
   <img src="file:///C:/Users/libin/Pictures/Typedown/6fca40da-3398-44db-9377-22f5b28cb877.png" title="" alt="6fca40da-3398-44db-9377-22f5b28cb877" style="zoom:80%;">
   
   查看本地IP，之后需要用主机添加该网络位置
   
   <img src="file:///C:/Users/libin/Pictures/Typedown/4ffd3593-ed7e-44f9-a4a8-90506edaad19.png" title="" alt="4ffd3593-ed7e-44f9-a4a8-90506edaad19" style="zoom:67%;">
   
   本地主机添加共享网络位置
   
   <img title="" src="file:///C:/Users/libin/Pictures/Typedown/740aafa1-c4b5-400c-8672-3df43c1548bc.png" alt="740aafa1-c4b5-400c-8672-3df43c1548bc" style="zoom:67%;">
   
   <img src="file:///C:/Users/libin/Pictures/Typedown/3490bf44-ea73-47a2-aae6-ea50ab3f5bb1.png" title="" alt="3490bf44-ea73-47a2-aae6-ea50ab3f5bb1" style="zoom:80%;">
   
   至此，已完成samba文件共享；可以在主机编写代码传入linux编译



3. 编写helloworld.cpp代码
   
   ```c
   #include <linux/init.h>
   #include <linux/module.h>
   #include <linux/kernel.h>
   
   static int __init helloworld_init(void)
   {
       printk("helloworld_init\n");
       return 0;
   }
   
   static void __exit helloworld_exit(void)
   {
       printk("helloworld_exit\n");
   }
   
   module_init(helloworld_init);
   module_exit(helloworld_exit);
   
   MODULE_AUTHOR("LIBIN");
   MODULE_DESCRIPTION("TEST MODULE");
   MODULE_LICENSE("GPL");  ```
   ```

4. 编写Makefile文件
   
   ```makefile
   obj-m += helloworld.o
   ```
   
   obj-[x]:用于描述需要编译的目标的属性
   
   - obj -y:编译为内核的一部分
   
   - obj -m:可加载模块；即动态链接
   
   - obj -$(CONFIG_YOUR_DEF);根据配置编译；本质还是y或者m

5. 编译成ko文件
   
   ```bash
    make -C /lib/modules/$(uname -r)/build M=`pwd` modules
   ```
   
   ![23082ce6-3e23-4c20-b18b-06c91c5445b4](file:///C:/Users/libin/Pictures/Typedown/23082ce6-3e23-4c20-b18b-06c91c5445b4.png)编译成ko文件后，安装该模块
   
   ```bash
   sudo insmod helloworld.ko
   ```
   
   ![73ee8561-9bea-4b39-bf54-272b88d4f520](file:///C:/Users/libin/Pictures/Typedown/73ee8561-9bea-4b39-bf54-272b88d4f520.png)使用dmesg查看日志；此时会打印helloworld_init，与代码一致；说明安装成功
    ![e4d1c4da-c8b8-4fc3-9eac-e1df3bebf48f](file:///C:/Users/libin/Pictures/Typedown/e4d1c4da-c8b8-4fc3-9eac-e1df3bebf48f.png)
    ![888db65f-a34d-4545-9802-31210a008679](file:///C:/Users/libin/Pictures/Typedown/888db65f-a34d-4545-9802-31210a008679.png)
   卸载helloworld模块后查看日志；会打印helloworld_exit，与代码一致；说明卸载成功。
    ![f4cf4eac-c8cd-4931-bf28-0ded64084a23](file:///C:/Users/libin/Pictures/Typedown/f4cf4eac-c8cd-4931-bf28-0ded64084a23.png)
   ![b5c552b4-3150-4b52-a810-f273824d626f](file:///C:/Users/libin/Pictures/Typedown/b5c552b4-3150-4b52-a810-f273824d626f.png)
   
   

6. 至此，第一个Linux驱动编写完成；但这个过程只是写了安装和卸载的信息打印；其实模块真正需要实现的功能并没有编写；例如我的驱动具体需要实现什么功能；需要在安装和卸载之外编写函数实现具体功能。


