LINUX_SRC=/build/linux
make -C $LINUX_SRC KCFLAGS="-march=armv7-a" ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- M=$PWD modules
