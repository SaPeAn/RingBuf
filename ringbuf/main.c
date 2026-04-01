#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "ringbuf.h"

uint8_t teststr[26];
uint8_t ringbuf[25];
RINGBUF_t RB;
uint8_t N_symb = 0;

int main(void)
{
	RingBuf_Init(ringbuf, 25, 1, &RB);
	for (int i = 0; i < 25; i++) ringbuf[i] = '0';
	while (1)
	{
		scanf("%s", teststr);
		N_symb = strlen(teststr);
		if (teststr[0] == '1')
		{
			RingBuf_DataPut((teststr + 1), (N_symb - 1), &RB);
			for (int i = 0; i < 25; i++) printf("%c ", ringbuf[i]);
			printf("\n\r");
			for (int i = 0; i < 25; i++) {
				if (i == RB.head) printf("H ");
				if (i != RB.head) printf("  ");
			}
			printf("\n\r");
			for (int i = 0; i < 25; i++) {
				if (i == RB.tail) printf("T ");
				if (i != RB.tail) printf("  ");
			}
		}
		if (teststr[0] == '0')
		{
			printf("\n\r");
			uint16_t buf_aval;
			RingBuf_Available(&buf_aval, &RB);
			if (RingBuf_DataRead(teststr + 1, N_symb - 1, &RB) == RINGBUF_OK) {
				teststr[buf_aval + 1] = 0;
			}
			else {
				teststr[1] = 0;
			}
			for (int i = 0; i < 25; i++) printf("%c ", ringbuf[i]);
			printf("\n\r");
			for (int i = 0; i < 25; i++) {
				if (i == RB.head) printf("H ");
				if (i != RB.head) printf("  ");
			}
			printf("\n\r");
			for (int i = 0; i < 25; i++) {
				if (i == RB.tail) printf("T ");
				if (i != RB.tail) printf("  ");
			}
			printf("\n\r%s",(teststr + 1));
		}
		printf("\n\r");
		uint16_t aval_len = 0;
		RingBuf_Available(&aval_len, &RB);
		printf("buf aval - %d\n\r", aval_len);
		getchar();
	}
	return 0;
}
