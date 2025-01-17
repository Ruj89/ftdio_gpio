# Disable module

sudo vim /etc/modprobe.d/blacklist-ftdi.conf
e scrivere
blacklist ftdi_sio

sudo udevadm control --reload
sudo udevadm trigger


e forse

sudo update-initramfs -u

# Install dependency

mkdir build
cd build/
cmake ../libs/libftdi
make
sudo make install

# Build

gcc src/main.c -lftdi1 -o main