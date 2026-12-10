/* STM32 Memory Game
 * Application firmware recovered from original project report.
 * Original STM32CubeIDE initialization files are not included.
 */

#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char sequence[20];
int level = 1;
const int MAX_LEVEL = 10;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
void lcd_send(uint8_t data, uint8_t rs);
void lcd_cmd(uint8_t cmd);
void lcd_data(uint8_t data);
void lcd_init(void);
void lcd_print(char *str);
void lcd_print_line2(char *str);
void lcd_clear_line2(void);
char scan_keypad(void);
char get_key(void);
void buzzer_beep(int duration_ms, int freq_delay);
void buzzer_success(void);
void buzzer_fail(void);
void generate_sequence(int length);
void show_sequence(int length);
void splash_screen(void);
void show_level(int lvl);
void countdown(void);
void success_screen(void);
void game_over_screen(void);

void lcd_send(uint8_t data, uint8_t rs) {
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, rs);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, 0);
  GPIOA->ODR = (GPIOA->ODR & 0xFF00) | data;
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, 1);
  HAL_Delay(2);
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, 0);
  HAL_Delay(2);
}

void lcd_cmd(uint8_t cmd) {
  lcd_send(cmd, 0);
  if (cmd == 0x01 || cmd == 0x02)
    HAL_Delay(5);
}

void lcd_data(uint8_t data) { lcd_send(data, 1); }

void lcd_init(void)

{
  HAL_Delay(100);
  lcd_send(0x30, 0);
  HAL_Delay(10);
  lcd_send(0x30, 0);
  HAL_Delay(10);
  lcd_send(0x30, 0);
  HAL_Delay(10);
  lcd_cmd(0x38);
  HAL_Delay(2);
  lcd_cmd(0x08);
  HAL_Delay(2);
  lcd_cmd(0x01);
  HAL_Delay(5);
  lcd_cmd(0x06);
  HAL_Delay(2);
  lcd_cmd(0x0C);
  HAL_Delay(2);
}

void lcd_print(char *str) {
  while (*str)
    lcd_data((uint8_t)(*str++));
}

void lcd_print_line2(char *str) {
  lcd_cmd(0xC0);
  lcd_print(str);
}

void lcd_clear_line2(void) {
  lcd_cmd(0xC0);
  lcd_print("          ");
}

void buzzer_beep(int duration_ms, int freq_delay) {
  uint32_t start = HAL_GetTick();
  while ((HAL_GetTick() - start) < (uint32_t)duration_ms) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, 1);
    for (volatile int i = 0; i < freq_delay; i++)
      ;
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, 0);
    for (volatile int i = 0; i < freq_delay; i++)
      ;
  }
}

void buzzer_success(void) {
  buzzer_beep(80, 1200); /* low */
  HAL_Delay(30);
  buzzer_beep(80, 900); /* mid */
  HAL_Delay(30);
  buzzer_beep(150, 600); /* high */
}

void buzzer_fail(void) {
  buzzer_beep(120, 800);
  HAL_Delay(30);
  buzzer_beep(120, 1400);
  HAL_Delay(30);
  buzzer_beep(300, 2500);
}

char scan_keypad(void) {
  uint16_t rows[4] = {GPIO_PIN_9, GPIO_PIN_8, GPIO_PIN_7, GPIO_PIN_6};
  char keys[4][3] = {
      {'3', '2', '1'}, {'6', '5', '4'}, {'9', '8', '7'}, {'#', '0', '*'}};

  for (int r = 0; r < 4; r++) {
    HAL_GPIO_WritePin(GPIOB,

                      GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9, 1);
    HAL_GPIO_WritePin(GPIOB, rows[r], 0);
    HAL_Delay(2);

    if (!HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_3))
      return keys[r][0];
    if (!HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4))
      return keys[r][1];
    if (!HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5))
      return keys[r][2];
  }
  return 0;
}

char get_key(void) {
  char key = 0;
  while (scan_keypad() != 0)
    HAL_Delay(10);
  HAL_Delay(20);
  while ((key = scan_keypad()) == 0)
    HAL_Delay(10);
  while (scan_keypad() != 0)
    HAL_Delay(10);
  HAL_Delay(30);
  return key;
}
void splash_screen(void) {
  /* --- Power-on chirp --- */
  buzzer_beep(60, 2000);
  HAL_Delay(40);
  buzzer_beep(60, 1200);
  HAL_Delay(40);
  buzzer_beep(100, 700);

  for (int f = 0; f < 3; f++) {
    lcd_cmd(0x08); /* display OFF */
    HAL_Delay(80);
    lcd_cmd(0x0C); /* display ON */
    lcd_cmd(0x80);
    lcd_print(" MEMORY GAME ");
    lcd_cmd(0xC0);
    HAL_Delay(100);
  }

  HAL_Delay(1000);

  char *msg = "Press any key";
  int msg_len = strlen(msg);

  for (int pos = 15; pos >= 0; pos--) {
    lcd_clear_line2();
    lcd_cmd((uint8_t)(0xC0 + pos));
    for (int i = 0; i < msg_len && (pos + i) < 16; i++)
      lcd_data((uint8_t)msg[i]);
    HAL_Delay(55);
  }
}

void show_level(int lvl) {
  char buf[17];
  int len;

  char num_tens = '0' + (lvl / 10);
  char num_ones = '0' + (lvl % 10);

  lcd_cmd(0x01);
  HAL_Delay(5);

  char line[17] = "** LEVEL ** ";
  line[9] = (lvl >= 10) ? num_tens : ' ';
  line[10] = num_ones;

  for (int i = 0; i < 16; i++) {
    lcd_cmd((uint8_t)(0x80 + i));
    lcd_data((uint8_t)line[i]);
    HAL_Delay(35);
  }
  lcd_cmd(0xC0);
  lcd_print("         ");
  HAL_Delay(600);
}

void countdown(void) {
  char *nums[3] = {"   3         ", "   2    ", "   1    "};

  for (int i = 0; i < 3; i++) {
    lcd_cmd(0x01);
    HAL_Delay(5);
    lcd_cmd(0x80);
    lcd_print(nums[i]);
    lcd_cmd(0xC0);
    lcd_print(" GET READY! ");
    buzzer_beep(80, 1200);
    HAL_Delay(750);
  }

  lcd_cmd(0x01);
  HAL_Delay(5);
  lcd_cmd(0x80);
  lcd_print(" GO!!!    ");
  lcd_cmd(0xC0);
  lcd_print("        ");
  buzzer_beep(150, 700);
  HAL_Delay(400);
}

void generate_sequence(int length) {
  for (int i = 0; i < length; i++)
    sequence[i] = (rand() % 9) + '1';
}

void show_sequence(int length) {
  lcd_cmd(0x01);
  HAL_Delay(5);
  lcd_cmd(0x80);
  lcd_print("Watch sequence:");

  for (int i = 0; i < length && i < 16; i++) {
    /* Flash each key in centre of row 2 */
    lcd_clear_line2();
    lcd_cmd(0xC7);
    lcd_data('[');
    lcd_data((uint8_t)sequence[i]);
    lcd_data(']');

    buzzer_beep(80, 900);
    HAL_Delay(380);

    lcd_clear_line2();
    HAL_Delay(180);
  }

  lcd_cmd(0x01);
  HAL_Delay(5);
  lcd_cmd(0x80);
  lcd_print("Enter:");
  lcd_cmd(0xC0);
}

void success_screen(void) {

  char *msg = "*** CORRECT! ***";
  int mlen = strlen(msg);

  for (int offset = 0; offset < mlen; offset++) {
    lcd_cmd(0x80);
    for (int i = 0; i < 16; i++)
      lcd_data((uint8_t)msg[(offset + i) % mlen]);
    HAL_Delay(90);
  }
  lcd_cmd(0x01);
  HAL_Delay(5);
  lcd_cmd(0x80);
  lcd_print(" ** NICE! ** ");
  lcd_cmd(0xC0);
  lcd_print(" Level cleared! ");
  buzzer_success();
  HAL_Delay(1600);
}

void game_over_screen(void) {
  for (int f = 0; f < 3; f++) {
    lcd_cmd(0x08);
    HAL_Delay(140);
    lcd_cmd(0x0C);
    lcd_cmd(0x80);
    lcd_print(" ** WRONG! ** ");
    lcd_cmd(0xC0);
    lcd_print(" GAME OVER! ");
    HAL_Delay(140);
  }

  buzzer_fail();
  HAL_Delay(800);

  /* Show correct sequence on row 2 */
  lcd_cmd(0x01);
  HAL_Delay(5);
  lcd_cmd(0x80);
  lcd_print("Answer was: ");
  lcd_cmd(0xC0);
  for (int i = 0; i < level + 2 && i < 16; i++)
    lcd_data((uint8_t)sequence[i]);

  HAL_Delay(3000);

  lcd_cmd(0x01);
  HAL_Delay(5);
  lcd_cmd(0x80);
  lcd_print("Restarting... ");
  lcd_cmd(0xC0);
  lcd_print("         ");
  HAL_Delay(1200);
}

int main(void) {
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  lcd_init();

  splash_screen();

  lcd_cmd(0x01);
  HAL_Delay(5);
  lcd_print("Press any key");
  while (scan_keypad() == 0)
    ;
  srand(HAL_GetTick());
  while (scan_keypad() != 0)
    HAL_Delay(10);

  while (1) {
    int length = level + 2;
    int success = 1;

    show_level(level);
    countdown();
    generate_sequence(length);
    show_sequence(length);

    for (int i = 0; i < length; i++) {
      char input = get_key();

      if (i < 16) {
        lcd_cmd((uint8_t)(0xC0 + i));
        lcd_data((uint8_t)input);
      }

      if (input != sequence[i]) {
        success = 0;
        break;
      } else {
        buzzer_beep(40, 800);
      }
    }

    if (success) {
      if (level >= MAX_LEVEL) {
        lcd_cmd(0x01);
        HAL_Delay(5);
        lcd_print("YOU WIN!!!");
        lcd_print_line2("Level 10 Clear!");
        buzzer_beep(1000, 600);
        HAL_Delay(4000);
        level = 1;
      } else {
        success_screen();
        level++;
      }
    } else {
      game_over_screen();
      level = 1;
    }
  }
}
