/* Bridge for Keil-style demos: newlib's printf() calls _write(),
 * Keil's calls fputc(). Forward every byte to the demo's own fputc(). */
#include <stdio.h>

int _write(int fd, char *buf, int len)
{
    (void)fd;                       /* stdout and stderr both go to the UART */
    for (int i = 0; i < len; i++)
        fputc(buf[i], stdout);      /* the demo's fputc() → SER_PutChar() → USART1 */
    return len;
}

/* newlib's scanf()/getchar() call _read(); Keil's call fgetc().
 * Forward to the demo's own fgetc(), which waits for one UART byte. */
int _read(int fd, char *buf, int len)
{
    (void)fd;
    if (len <= 0)
        return 0;
    buf[0] = (char)fgetc(stdin);    /* demo's fgetc(): blocks until USART1 RXNE */
    return 1;                       /* one byte at a time is fine; newlib calls again for more */
}

// Keil's printf is unbuffered; newlib's stdout is line-buffered.
// Prompts without '\n' (e.g. "Please Set Hours") would stay invisible.
__attribute__((constructor))
static void keil_unbuffered_stdout(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
}
