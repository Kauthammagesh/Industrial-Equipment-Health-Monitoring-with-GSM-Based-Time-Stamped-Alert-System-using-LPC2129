#include <LPC21XX.H>

#include <string.h>


// Pins NA: 8-13(lcd) 4-7(mcp3204) 2-3(rtc) 0-1(gsm) 18-19(motor) 

/*------------------------------- LCD Headers -------------------------------------------*/

#define lcd_d 0XF << 8

#define rs 1 << 12

#define e 1 << 13


void lcd_init(void);

void lcd_command(unsigned char );

void lcd_data(unsigned char );

void lcd_string(unsigned char *);

void lcd_int(int);

void lcd_float(float ); 


/*------------------------------- Delay Headers -------------------------------------------*/

void delay_ms(unsigned int );


/*------------------------------- UART Headers -------------------------------------------*/

void uart0_config(void);

void uart0_tx(unsigned char);

unsigned char uart0_rx(void);

void uart0_txstr(unsigned char *);




/*---------------------------- Display  Headers ---------------------------------------*/

void display_title(void);


/*---------------------------- I2C Headers ---------------------------------------*/

//defines for pin function selection


#define SCL_EN  0x00000010


#define SDA_EN  0x00000040




//defines for I2C_SPEED Configuration 

#define CCLK      60000000  //Hz

#define PCLK      CCLK/4    //Hz

#define I2C_SPEED 100000    //Hz

#define LOADVAL   ((PCLK/I2C_SPEED)/2)


//bit defines for I2CONSET sfr

#define   AA_BIT 2

#define   SI_BIT 3

#define  STO_BIT 4

#define  STA_BIT 5

#define I2EN_BIT 6


void init_i2c(void);

void i2c_start(void);

void i2c_stop(void);

void i2c_restart(void);

void i2c_write(unsigned char);




unsigned char i2c_read(void);

unsigned char i2c_ack(void);

unsigned char i2c_nack(void);

unsigned char i2c_masterack(void);


/*---------------------------- EEPROM Headers ---------------------------------------*/

void i2c_eeprom_write(unsigned char ,unsigned char ,unsigned char );

unsigned char i2c_eeprom_read(unsigned char ,unsigned char );

void i2c_eeprom_page_write(unsigned char ,unsigned char ,unsigned char *,unsigned char );

void i2c_eeprom_seq_read(unsigned char ,unsigned char,unsigned char *,unsigned char );


/*---------------------------- RTC Headers ---------------------------------------*/

void rtc(void);

extern unsigned char hr, min, sec;


/*---------------------------- SPI Headers ---------------------------------------*/

#define CS 1<<7


// SPCR Bits Setting 

#define Mode_0     0x00  // CPOL 0 CPHA 0

#define Mode_1     0x08  // CPOL 0 CPHA 1

#define Mode_2     0x10  // CPOL 1 CPHA 0

#define Mode_3     0x18  // CPOL 1 CPHA 1

#define MSTR_BIT   5     // SPI0 as Master 

#define LSBF_BIT   6     // default MSB first,if set LSB first

#define SPIE_BIT   7     //SPI Interrupt Enable Bit


// SPSR bits

#define SPIF_BIT   7    // Data Transfer Completion Flag


//SPINT bit

#define SPIINTF_BIT 0   //SPI Interrupt Flag Bit

#define SETBIT(WORD, BITPOS)       (WORD |= 1<<BITPOS)

#define CLRBIT(WORD, BITPOS)       (WORD&=~(1<<BITPOS))

#define CPLBIT(WORD, BITPOS)       (WORD^=(1<<BITPOS))

#define WRITEBIT(WORD, BITPOS,BIT) (BIT ? SETBIT(WORD,BITPOS): CLRBIT(WORD,BITPOS))

#define READBIT(WORD, BIT)         ((WORD>>BIT) & 1)


void init_spi0(void);

unsigned char spi0(unsigned char);


/*---------------------------- ADC Headers ---------------------------------------*/

unsigned int Read_ADC_MCP3204(unsigned char );

float read_temperature(void);




/*---------------------------- main.c Headers ---------------------------------------*/

#define TEMP_THRESHOLD 50.0

extern unsigned char abnormal_flag;


/*------------------------------- GSM Headers -------------------------------------------*/

void gsm_init(void);

void gsm_send_sms(float, unsigned char*, unsigned char*, unsigned char, unsigned char, unsigned char);

/*------------------------------- Motor Headers -------------------------------------------*/

void motor_init(void);
void motor_on(void);
void motor_off(void);

#define in1 1<<18
#define in2 1<<19


