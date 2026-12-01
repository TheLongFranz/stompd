SUMMARY = "stompd-engine for running the audio service"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

FILESEXTRAPATHS:prepend := "${THISDIR}/../../..:"
SRC_URI = "file://cmake file://CMakeLists.txt file://CMakePresets.json file://engine file://stompd-engine.service"

S = "${UNPACKDIR}"

SYSTEMD_SERVICE:${PN} = "stompd-engine.service"

inherit cmake systemd useradd

TOOLCHAIN = "clang"

DEPENDS += "alsa-lib lld-native"

USERADD_PACKAGES = "${PN}"
GROUPADD_PARAM:${PN} = "--system stompd"
USERADD_PARAM:${PN} = "--system --no-create-home --shell /bin/false --gid stompd --groups audio stompd-engine"

do_install:append() {
    install -Dm 0644 ${UNPACKDIR}/stompd-engine.service ${D}${systemd_system_unitdir}/stompd-engine.service
}

EXTRA_OECMAKE = "-DSTOMPD_BUILD_UI=OFF -DBUILD_TESTING=OFF \
    -DCMAKE_LINKER_TYPE=LLD \
    -DCMAKE_CXX_COMPILER_CLANG_SCAN_DEPS=${STAGING_BINDIR_NATIVE}/clang-scan-deps \
    -DCMAKE_CXX_STDLIB_MODULES_JSON=${RECIPE_SYSROOT}${libdir}/libstdc++.modules.json"

CXXFLAGS:append = " -U_FORTIFY_SOURCE"