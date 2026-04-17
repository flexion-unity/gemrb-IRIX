# SPDX-FileCopyrightText: 2011 Contributors to the GemRB project <https://gemrb.org>
#
# SPDX-License-Identifier: GPL-2.0-or-later

IF (FREETYPE_LIBRARIES)
	INCLUDE_DIRECTORIES( ${FREETYPE_INCLUDE_DIRS})
	INCLUDE_DIRECTORIES(${Iconv_INCLUDE_DIR})

	# FT_Reference_Face was added in FreeType 2.4.2. Some platforms ship newer
	# headers against an older library (e.g. IRIX), so test the library itself.
	INCLUDE(CheckLibraryExists)
	CHECK_LIBRARY_EXISTS("${FREETYPE_LIBRARIES}" FT_Reference_Face "" HAVE_FT_REFERENCE_FACE)

	ADD_GEMRB_PLUGIN (TTFImporter TTFFontManager.cpp TTFFont.cpp Freetype.cpp)
	TARGET_LINK_LIBRARIES(TTFImporter ${FREETYPE_LIBRARIES})
	TARGET_LINK_LIBRARIES(TTFImporter ${Iconv_LIBRARY} ${CHARSET_LIBRARY})
	# On IRIX the system /usr/lib32/libfreetype.so.7 is FreeType 2.1.5 (Ghostscript),
	# which crashes on MIPS due to unaligned cmap access. The SGUG port at
	# /usr/sgug/lib32/libfreetype.so.6 is the correct alignment-safe build.
	# Embed its directory as RPATH so rld finds it before the system copy.
	IF(CMAKE_SYSTEM_NAME MATCHES "IRIX")
		GET_FILENAME_COMPONENT(_ft_libdir "${FREETYPE_LIBRARIES}" DIRECTORY)
		SET_TARGET_PROPERTIES(TTFImporter PROPERTIES
			INSTALL_RPATH "${_ft_libdir}"
			BUILD_RPATH   "${_ft_libdir}")
	ENDIF()
	IF (HAVE_FT_REFERENCE_FACE)
		TARGET_COMPILE_DEFINITIONS(TTFImporter PRIVATE HAVE_FT_REFERENCE_FACE=1)
	ENDIF()
ENDIF (FREETYPE_LIBRARIES)
