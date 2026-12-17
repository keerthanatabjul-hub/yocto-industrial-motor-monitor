#!/bin/sh

modprobe libcomposite 2>/dev/null || true

mountpoint -q /sys/kernel/config || mount -t configfs none /sys/kernel/config 2>/dev/null || true

G=/sys/kernel/config/usb_gadget/bbb_usb_ssh

if [ ! -d "$G" ]; then
    mkdir -p "$G"

    echo 0x1d6b > "$G/idVendor"
    echo 0x0104 > "$G/idProduct"
    echo 0x0100 > "$G/bcdDevice"
    echo 0x0200 > "$G/bcdUSB"

    mkdir -p "$G/strings/0x409"
    echo "BBBUSBSSH001" > "$G/strings/0x409/serialnumber"
    echo "BeagleBone" > "$G/strings/0x409/manufacturer"
    echo "BBB USB SSH Gadget" > "$G/strings/0x409/product"

    mkdir -p "$G/configs/c.1/strings/0x409"
    echo "USB SSH ECM Config" > "$G/configs/c.1/strings/0x409/configuration"
    echo 250 > "$G/configs/c.1/MaxPower"

    mkdir -p "$G/functions/ecm.usb0"
    echo "02:1A:11:00:00:01" > "$G/functions/ecm.usb0/dev_addr"
    echo "02:1A:11:00:00:02" > "$G/functions/ecm.usb0/host_addr"

    ln -sf "$G/functions/ecm.usb0" "$G/configs/c.1/"
fi

UDC="$(ls /sys/class/udc 2>/dev/null | head -n 1)"

if [ -n "$UDC" ]; then
    CURRENT="$(cat "$G/UDC" 2>/dev/null || true)"
    if [ -z "$CURRENT" ]; then
        echo "$UDC" > "$G/UDC"
    fi
fi

for i in 1 2 3 4 5
do
    if ip link show usb0 >/dev/null 2>&1; then
        break
    fi
    sleep 1
done

if ip link show usb0 >/dev/null 2>&1; then
    ip link set usb0 up
    ip addr show usb0 | grep -q "192.168.7.2/24" || ip addr add 192.168.7.2/24 dev usb0
fi

exit 0
