#!/bin/sh -e

# ADB启动必需的核心环境变量
CONFIGFS_DIR=/sys/kernel/config
USB_GROUP=rockchip
USB_GADGET_DIR=$CONFIGFS_DIR/usb_gadget/$USB_GROUP
ADB_INSTANCE=ffs.adb
ADB_MOUNT_POINT=/dev/usb-ffs/adb

# 启动回环接口
ifconfig lo up
# 挂载/dev/pts
mkdir -p /dev/pts
mount -t devpts -o mode=0620,ptmxmode=0000,gid=5 none /dev/pts

# 核心启动流程
echo "开始初始化ADB服务..."

# 1. 挂载configfs（USB Gadget依赖）
mount -t configfs none $CONFIGFS_DIR

# 2. 创建USB Gadget基础目录
mkdir -p $USB_GADGET_DIR

# 3. 初始化USB Gadget配置
cd $USB_GADGET_DIR
# 基础USB属性配置
echo "0x2207" > idVendor
echo "0x0310" > bcdDevice
# 字符串属性
SERIAL=$(grep Serial /proc/cpuinfo | cut -d':' -f2 || echo "0123456789ABCDEF")
mkdir -p strings/0x409
echo ${SERIAL} > strings/0x409/serialnumber
echo "Rockchip" > strings/0x409/manufacturer
echo "rk3xxx" > strings/0x409/product
# 配置项
mkdir -p configs/b.1
echo 500 > configs/b.1/MaxPower

# 4. 创建ADB function实例并准备
mkdir -p $USB_GADGET_DIR/functions/$ADB_INSTANCE
cd $USB_GADGET_DIR/functions/$ADB_INSTANCE

# 挂载functionfs到ADB节点
mkdir -p $ADB_MOUNT_POINT
mount adb $ADB_MOUNT_POINT -t functionfs
# 启动adbd
echo "启动adbd进程..."
cd /; adbd 2>&1 &
# 等待/dev/usb-ffs/adb被访问
echo "等待$ADB_MOUNT_POINT被访问..."
for i in `seq 200`;do
	if lsof $ADB_MOUNT_POINT; then
		break
	fi
	sleep .01
done

# 5. 建立config到ADB function的软链接
ln -s $USB_GADGET_DIR/functions/$ADB_INSTANCE $USB_GADGET_DIR/configs/b.1/f-adb

# 6. 绑定UDC设备（使USB Gadget生效）
USB_UDC=$(ls /sys/class/udc/ | head -n 1)
if [ -n "$USB_UDC" ]; then
	echo $USB_UDC > $USB_GADGET_DIR/UDC
fi

echo "ADB服务启动完成"

while ! killall apphilogcat; do sleep 1; done&
echo 0 > /proc/sys/kernel/printk

echo "hilog and kernel log is off...\n"

exit 0
