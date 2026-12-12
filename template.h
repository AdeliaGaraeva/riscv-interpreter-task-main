extern long read( int fd, char* data, long maxlen);
extern long write( int fd, const char* data, long len);
extern __attribute__((noreturn)) void exit( long status);

#define CREATE_TEST( name, type0, operation, type1, type_res)   \
    int name( type0 op0, type1 op1, type_res res)               \
    {                                               \
        if ( ((op0) operation (op1)) != (res) )     \
        {                                           \
            return 1;                               \
        }                                           \
        return 0;                                   \
    }
