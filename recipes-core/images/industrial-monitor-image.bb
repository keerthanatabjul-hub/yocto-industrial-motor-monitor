SUMMARY = "Custom Yocto image for BeagleBone Black industrial motor monitor"
LICENSE = "MIT"

inherit core-image

IMAGE_FEATURES += "ssh-server-dropbear debug-tweaks"

IMAGE_INSTALL:append = " industrial-monitor libgpiod libgpiod-tools i2c-tools"
