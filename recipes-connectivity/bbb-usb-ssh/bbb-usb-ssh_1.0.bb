SUMMARY = "BeagleBone USB SSH gadget using configfs"
LICENSE = "CLOSED"

SRC_URI = "file://setup-usb-ssh.sh \
           file://bbb-usb-ssh.service"

S = "${WORKDIR}"

inherit systemd

RDEPENDS:${PN} += "iproute2 dropbear"

SYSTEMD_SERVICE:${PN} = "bbb-usb-ssh.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install() {
    install -d ${D}${bindir}
    install -m 0755 ${WORKDIR}/setup-usb-ssh.sh ${D}${bindir}/setup-usb-ssh.sh

    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/bbb-usb-ssh.service ${D}${systemd_system_unitdir}/bbb-usb-ssh.service
}

FILES:${PN} += "${bindir}/setup-usb-ssh.sh ${systemd_system_unitdir}/bbb-usb-ssh.service"
