# SGI IRIX

Target: SGI IRIX 6.5, big-endian MIPS
Toolchain: GCC 9.2.0, CMake 3.17.2, SDL2 (SW renderer)

Compiled and tested with SGUG-RSE


## Build instructions

```sh
mkdir build && cd build
cmake .. \
  -DCMAKE_BUILD_TYPE=Debug \
  -DSDL_BACKEND=SDL2 \
  -DOPENGL_BACKEND=None \
  -DUSE_OPENAL=OFF \
  -DUSE_LIBVLC=OFF \
  -DDISABLE_WERROR=1 \
  -DLAYOUT=home \
  -DCMAKE_INSTALL_PREFIX=/usr/local/gemrb \
  -DCMAKE_PREFIX_PATH=/usr/sgug \
  -DCMAKE_LIBRARY_PATH=/usr/sgug/lib32 \
  -DFREETYPE_LIBRARY=/usr/sgug/lib32/libfreetype.so.6 \
  -DFREETYPE_INCLUDE_DIRS=/usr/sgug/include/freetype2
make -j$(nproc)
```

## Game configuration

Full screen display in SGUG-RSE does not work. Make sure you run the game in a window.

Example game cfg file for Icewind Dale 2 when run from the build directory:

IcewindDale2.cfg:

```ini
GameType=iwd2 
GamePath=/myapps/GemRB/IcewindDale2 
GemRBPath=../gemrb 
PluginsPath=./gemrb/plugins/ 
Width=800 
Height=600 
SkipIntroVideos=1 
CachePath=/tmp/gemrb.cache/ 
AudioDriver=sdlaudio 
```