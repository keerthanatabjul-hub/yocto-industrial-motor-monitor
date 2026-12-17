SUMMARY = "Industrial motor monitoring and safety shutdown application"
DESCRIPTION = "C application for BeagleBone Black motor control, IR stall detection, flame shutdown, EEPROM fault logging and config-based safety thresholds."
LICENSE = "CLOSED"

SRC_URI = "file://industrial-monitor"

S = "${WORKDIR}/industrial-monitor"

DEPENDS += "libgpiod"
RDEPENDS:${PN} += "libgpiod"

inherit systemd

SYSTEMD_SERVICE:${PN} = "industrial-monitor.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

EXTRA_OEMAKE = "CC='${CC}' CFLAGS='${CFLAGS}' CPPFLAGS='${CPPFLAGS} -I${S}/include' LDFLAGS='${LDFLAGS}' SYSTEMD_DIR='${systemd_system_unitdir}'"

do_compile() {
    oe_runmake
}

do_install() {
    oe_runmake install DESTDIR=${D}
}

FILES:${PN} += "${systemd_system_unitdir}/industrial-monitor.service ${sysconfdir}/industrial-monitor.conf"
