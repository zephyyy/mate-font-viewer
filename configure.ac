AC_INIT([mate-font-viewer], [1.24.1], [http://www.mate-desktop.org/])

AC_CONFIG_MACRO_DIR([m4])
AC_CONFIG_HEADERS([config.h])

AM_INIT_AUTOMAKE([1.9 no-dist-gzip dist-xz tar-ustar])

AC_PROG_CC
AM_PROG_CC_C_O
AC_HEADER_STDC
AM_PROG_LIBTOOL
AC_CHECK_LIB(m, floor)

PKG_CHECK_MODULES(GMODULE,gmodule-2.0,[GMODULE_ADD="gmodule-2.0"],[GMODULE_ADD=""])
COMMON_MODULES="gtk+-2.0 >= 2.24
 $GMODULE_ADD
 glib-2.0 >= 2.50
 gio-2.0"

PKG_CHECK_MODULES(GIO, gio-2.0)
PKG_CHECK_MODULES(GLIB, glib-2.0 >= $GLIB_REQUIRED $GMODULE_ADD)

PKG_CHECK_MODULES(FONT_VIEWER, $COMMON_MODULES fontconfig freetype2)

AC_CONFIG_FILES([
Makefile
font-viewer/Makefile
man/Makefile
])
AC_OUTPUT

echo "
Compiler:       ${CC}
Compiler flags: ${CFLAGS}
Linker flags:   ${LDFLAGS}
"
