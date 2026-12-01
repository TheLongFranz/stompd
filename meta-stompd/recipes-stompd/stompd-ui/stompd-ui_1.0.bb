SUMMARY = "stompd user interface"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

FILESEXTRAPATHS:prepend := "${THISDIR}/../../..:"
SRC_URI = "file://cmake file://CMakeLists.txt file://CMakePresets.json file://ui file://stompd-ui.service"
S = "${UNPACKDIR}/ui"

SYSTEMD_SERVICE:${PN} = "stompd-ui.service"

inherit qt6-cmake systemd useradd

TOOLCHAIN = "clang"

DEPENDS += "qtbase qtdeclarative qtdeclarative-native lld-native"
RDEPENDS:${PN} += "qtbase-plugins qtdeclarative-qmlplugins ttf-dejavu-sans stompd-qt-config"

USERADD_PACKAGES = "${PN}"
GROUPADD_PARAM:${PN} = "--system stompd"
USERADD_PARAM:${PN} = "--system --no-create-home --shell /bin/false --gid stompd --groups video stompd-ui"

do_install:append() {
    install -Dm 0644 ${UNPACKDIR}/stompd-ui.service ${D}${systemd_system_unitdir}/stompd-ui.service
}

EXTRA_OECMAKE = "-DSTOMPD_BUILD_ENGINE=OFF -DBUILD_TESTING=OFF \
    -DCMAKE_LINKER_TYPE=LLD \
    -DCMAKE_CXX_COMPILER_CLANG_SCAN_DEPS=${STAGING_BINDIR_NATIVE}/clang-scan-deps \
    -DCMAKE_CXX_STDLIB_MODULES_JSON=${RECIPE_SYSROOT}${libdir}/libstdc++.modules.json"

CXXFLAGS:append = " -U_FORTIFY_SOURCE"