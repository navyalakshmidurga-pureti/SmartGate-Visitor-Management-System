// Function declaration to initialize the LCD
void LCD_Init(void);

// Function declaration to send a command to the LCD
void LCD_Command(unsigned char cmd);

// Function declaration to send a character or data to the LCD
void LCD_Data(unsigned char data);

// Function declaration to display a string on the LCD
void LCD_string(char *str);

// Function declaration to clear the LCD display
void LCD_Clear(void);

// Function declaration to move the LCD cursor to the specified row and column
void LCD_Goto(unsigned char row,unsigned char col);
