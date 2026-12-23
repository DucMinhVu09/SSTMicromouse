#!/usr/bin/env bash
# ARDUINO_AVR_DIR points to the Arduino AVR Boards core, avr-gcc must be in PATH.
set -eu
cd "$(dirname "$0")/.."
a=${ARDUINO_AVR_DIR:?Set ARDUINO_AVR_DIR}
b=$(mktemp -d)
trap 'rm -rf "$b"' EXIT
flags=(-Os -flto -mmcu=atmega328p -DF_CPU=16000000UL -DARDUINO=10819 -DARDUINO_ARCH_AVR -DARDUINO_AVR_NANO -I"$a/cores/arduino" -I"$a/variants/eightanaloginputs" -ffunction-sections -fdata-sections)
cxx=(-std=gnu++11 -fno-exceptions -fno-threadsafe-statics -fpermissive)
for f in "$a"/cores/arduino/*.{c,cpp,S}; do
  o="$b/$(basename "$f").o"
  if [[ $f == *.cpp ]]; then avr-g++ "${flags[@]}" "${cxx[@]}" -c "$f" -o "$o"
  else avr-gcc "${flags[@]}" -c "$f" -o "$o"; fi
  avr-gcc-ar rcs "$b/core.a" "$o"
done
for sketch in bench mazerunner-core; do
  avr-g++ "${flags[@]}" "${cxx[@]}" -x c++ -c firmware/$sketch/$sketch.ino -o "$b/app.o"
  avr-gcc -Os -flto -mmcu=atmega328p -Wl,--gc-sections "$b/app.o" "$b/core.a" -lm -o "$b/$sketch.elf"
  avr-size -C --mcu=atmega328p "$b/$sketch.elf"
  avr-size "$b/$sketch.elf" | awk 'NR==2 {if($1+$2>30720 || $2+$3>2048)exit 1}'
done
