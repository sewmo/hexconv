# hexconv

A command-line tool that converts decimal numbers to hexadecimal and back, in C.

**Created:** 15 July 2026 or earlier  
**Last changed:** 15 July 2026

## About

hexconv detects whether a number is decimal or hexadecimal, and converts it to the other. The number can be an argument or come from standard input, so you can pipe the output of other programs into it.

## Tools and libraries

- GCC and Make
- C standard library
- Linux or another Unix-like system

## Building

```
git clone https://github.com/sewmo/hexconv.git
cd hexconv
make
```

To install it to `/usr/local/bin`, or remove it again:

```
sudo make install
sudo make uninstall
```

## Usage

```
$ ./hexconv 255
0x00FF
$ ./hexconv 0xFF
255
$ echo 255 | ./hexconv
0x00FF
```

Hexadecimal numbers must start with `0x`.

## Known bugs

- Decimal numbers above 65535 are rejected as too large.
- Hexadecimal numbers above `0x7FFFFFFF` overflow. `0xFFFFFFFF` becomes -1.
- Negative hexadecimal numbers give a wrong result.
- Invalid digits, as in `0xZZ`, print an error but are still converted.

## License

MIT, see [LICENSE](LICENSE).
