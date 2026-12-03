# common — shared, hardware-independent code

Libraries in `common/lib/` must compile both for the ESP8266 (Arduino) and on a host PC
(PlatformIO `native` environment) so they can be unit-tested. They must not include
board-specific drivers.
