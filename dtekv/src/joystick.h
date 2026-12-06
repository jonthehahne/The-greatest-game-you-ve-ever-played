#define JOY_LEFT (1u << 15)
#define JOY_RIGHT (1u << 17)
#define JOY_DOWN (1u << 13)
#define JOY_UP (1u << 11)
#define JOY_MID (1u << 19)
#define JOY_RST (1u << 23)

void joy_init(void);
unsigned int joy_read(void);     // bits set while held
unsigned int joy_pressed(void);  // bits set only on the call where a push began
