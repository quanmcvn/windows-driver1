#define IOCTL_HELLO \
    CTL_CODE(FILE_DEVICE_UNKNOWN, \
              0x800, \
              METHOD_BUFFERED, \
              FILE_ANY_ACCESS)