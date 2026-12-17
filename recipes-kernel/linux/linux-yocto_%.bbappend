FILESEXTRAPATHS:prepend := "${THISDIR}/linux-yocto/files:"

SRC_URI += "file://usb-configfs-gadget.cfg"
SRC_URI += "file://lm35-adc.cfg"
SRC_URI += "file://0001-am335x-enable-adc0.patch"
