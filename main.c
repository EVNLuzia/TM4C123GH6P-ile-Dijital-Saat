#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/timer.h"

#define BASLANGIC_SAAT   0U
#define BASLANGIC_DAKIKA 0U
#define BASLANGIC_SANIYE 0U

#define LCD_PORT GPIO_PORTB_BASE
#define RS GPIO_PIN_0
#define E  GPIO_PIN_1
#define VERI (GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7)

static uint32_t saatHz;

static void bekle_us(uint32_t us)
{
    SysCtlDelay(((saatHz + 2999999U) / 3000000U) * us);
}

/* Ust dort biti PB4-PB7'ye yaz ve E darbesi ver. */
static void LCD_Yarim(uint8_t veri)
{
    GPIOPinWrite(LCD_PORT, VERI, veri & 0xF0U);
    bekle_us(2);
    GPIOPinWrite(LCD_PORT, E, E);
    bekle_us(2);
    GPIOPinWrite(LCD_PORT, E, 0);
    bekle_us(2);
}

static void LCD_Gonder(uint8_t veri, bool karakter)
{
    GPIOPinWrite(LCD_PORT, RS, karakter ? RS : 0);
    LCD_Yarim(veri);
    LCD_Yarim((uint8_t)(veri << 4));
    bekle_us(60);
}

static void LCD_Yazi(const char *metin)
{
    while (*metin != '\0')
    {
        LCD_Gonder((uint8_t)*metin, true);
        ++metin;
    }
}

static void LCD_Baslat(void)
{
    uint8_t i;
    GPIOPinWrite(LCD_PORT, RS | E | VERI, 0);
    bekle_us(40000);

    for (i = 0; i < 3; ++i)
    {
        LCD_Yarim(0x30);
        bekle_us(5000);
    }
    LCD_Yarim(0x20);
    bekle_us(1000);
    LCD_Gonder(0x28, false);  /* 4 bit, 2 satir */
    LCD_Gonder(0x0C, false);  /* Ekran acik */
    LCD_Gonder(0x06, false);  /* Imlec saga ilerler */
    LCD_Gonder(0x01, false);  /* Ekrani temizle */
    bekle_us(3000);
}

static void IkiHane(char *hedef, uint32_t sayi)
{
    hedef[0] = (char)('0' + sayi / 10U);
    hedef[1] = (char)('0' + sayi % 10U);
}

static void SaatiYaz(uint32_t gunSaniyesi)
{
    char metin[] = "00:00:00";
    IkiHane(&metin[0], gunSaniyesi / 3600U);
    IkiHane(&metin[3], (gunSaniyesi / 60U) % 60U);
    IkiHane(&metin[6], gunSaniyesi % 60U);
    LCD_Gonder(0xC4, false);  /* Alt satirda ortala */
    LCD_Yazi(metin);
}

int main(void)
{
    uint32_t gunSaniyesi = BASLANGIC_SAAT * 3600U
                         + BASLANGIC_DAKIKA * 60U
                         + BASLANGIC_SANIYE;

    SysCtlClockSet(SYSCTL_SYSDIV_5 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);
    saatHz = SysCtlClockGet();

    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB)) { }
    GPIOPinTypeGPIOOutput(LCD_PORT, RS | E | VERI);

    LCD_Baslat();
    LCD_Gonder(0x81, false);
    LCD_Yazi("IBRAHIM AKCAY");
    SaatiYaz(gunSaniyesi);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) { }
    TimerDisable(TIMER0_BASE, TIMER_A);
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, saatHz - 1U);
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerEnable(TIMER0_BASE, TIMER_A);

    while (1)
    {
        if (TimerIntStatus(TIMER0_BASE, false) & TIMER_TIMA_TIMEOUT)
        {
            TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
            gunSaniyesi = (gunSaniyesi + 1U) % 86400U;
            SaatiYaz(gunSaniyesi);
        }
    }
}
