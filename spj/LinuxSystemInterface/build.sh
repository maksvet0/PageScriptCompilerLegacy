meson setup buildDir --reconfigure
cd buildDir
meson compile
cp libLinuxSystemInterface.so ../../../res/systems_interfaces/LinuxSystemInterface.so
