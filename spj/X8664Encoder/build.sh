meson setup buildDir --reconfigure
cd buildDir
meson compile
cp libX8664Encoder.so ../../../res/encoders/X8664Encoder.so
