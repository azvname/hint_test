#include <TFT_eSPI.h>
#include <SD.h>
#include <FS.h>
#include <SPI.h>
// #include <list>
// #include <bits/stdc++.h>

// #define TFT_INVERSION_OFF

TFT_eSPI tft = TFT_eSPI();


// HSPI interface and VSPI interface two choices
#define  hspi
// #define  vspi
// #ifdef vspi
// SPIClass sdSPI(VSPI);
// #define SD_MISO     19
// #define SD_MOSI     23
// #define SD_SCLK     18
// #define SD_CS       5

// #else
SPIClass sdSPI(HSPI);
#define SD_MISO     27 //12
#define SD_MOSI     13
#define SD_SCLK     14
#define SD_CS       15

// #endif






int SD_init();
void listDir(fs::FS &, const char *, uint8_t);
String readFile(fs::FS &fs, const char * path);












uint16_t color24to16( uint8_t r, uint8_t g, uint8_t b ){
    uint16_t c = ((r & 0xF8)<<8) | ((g & 0xFC)<<3) | ((b & 0xF8)>>3);
    // c>>=8;
    Serial.println(c, HEX);
    return c;
}



#define xpin 34
#define ypin 35
#define button_pin 32


const int buffer_dir_content_size = 500;
String buffer_dir_content[buffer_dir_content_size];


int index_current_file = 0;
int index_start_page = 0;
int file_is_open = 0;
String file_content="";
int count_files = 0;
String* arr;
int count_lines_in_file = 0;
// List<String> l = {};
int new_record = 0;
int file_pos=0;


void printDir(int index_select_file=-1, int start_index=0) {
  tft.setCursor(0, 0);
  tft.setTextSize(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor( color24to16(0,200,255) );

  for(int i=start_index;i<count_files;i++) {
    if(i==index_select_file) {
      tft.setTextColor( color24to16(255,0,0) );
      tft.println(buffer_dir_content[i]);
      tft.setTextColor( color24to16(0,200,255) );
    }else{
      tft.println(buffer_dir_content[i]);
    }

  }
}

void openFile(int index_current_file) {
  file_is_open = 1;
  tft.setCursor(0, 0);
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(1);
  String content = readFile(SD, ("/"+buffer_dir_content[index_current_file]).c_str());

  tft.println(content);
  return;
  int count_new_line = 0;
  int length_word = 0;
  int startIndex = 0;
  int stop=0;

  // tft.println(str);
  for(int i=0; i<strlen(content.c_str()); i++) {
    if(content[i]=='\n') {
      count_new_line++;
    }
  }
  arr = new String[count_new_line];
  count_lines_in_file=count_new_line;
  count_new_line=0;


  for(int i=0; i<strlen(content.c_str()); i++) {
    if(content[i]=='\n') {


      String substring = content.substring(startIndex, startIndex + length_word);
      // tft.println(String(count_new_line)+") "+substring);
      tft.println(substring);
      arr[count_new_line] = substring;
      count_new_line++;
      // l.push_back(substring);
      startIndex = length_word;

      length_word = 0;

    }else{
      length_word++;
    }
  }

}

void goUp() {
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
  tft.setTextSize(1);


  const char* str = file_content.c_str();
  
  if(file_pos>20) {
    file_pos-=20;
    str+=file_pos;

    tft.println(str);
  }
  // if(new_record > 0) {
  //   new_record--;
  // }
  // for(int i=0+new_record;i<20+new_record;i++){
  //   tft.println(arr[i]);
  // }


}

void goDown() {
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
  tft.setTextSize(1);




  const char* str = file_content.c_str();
  
  file_pos+=20;
  str+=file_pos;
  
  tft.println(str);


  // if(new_record < count_lines_in_file-1) {
  // if(new_record < -1) {
  //   new_record+=20;
  // }
  // for(int i=0+new_record;i<count_lines_in_file-1;i++){
  //   tft.print(arr[i]);
  // }

  
}

void setup() {
  Serial.begin(115200);
  delay(500);

	// Spisok<String> *les = creat("Хуй");
  // add_element_end("Пизда", les);
	// add_element_end("Залупа", les);

  // for (auto i : les) 
  //   Serial.println(i);
  // delay(100000);


  Serial.println("INFO test 1");
  pinMode(xpin, INPUT);
  pinMode(ypin, INPUT);
  pinMode(button_pin, INPUT_PULLUP);



  Serial.println("INFO test 2");




  color24to16(0xC8, 0x8C, 0x1E);

  tft.init();
  tft.setRotation(4);
  tft.fillScreen(TFT_BLACK);

  Serial.println("INFO test 3");

  tft.setCursor(0, 0);
  tft.setTextSize(1);
  tft.println("абвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ");
  tft.setTextSize(2);
  tft.setTextColor( color24to16(255,0,0) );
  tft.println("каждый");
  tft.setTextColor( color24to16(255,128,0) );
  tft.println("охотник");
  tft.setTextColor( color24to16(255,255,0) );
  tft.println("желает");
  tft.setTextColor( color24to16(0,255,0) );
  tft.println("знать");
  tft.setTextColor( color24to16(0,255,255) );
  tft.println("где");
  tft.setTextColor( color24to16(0,0,255) );
  tft.println("сидит");
  tft.setTextColor( color24to16(255,0,255) );
  tft.println("фазан");
  tft.println("fuck you");
  

  #ifdef hspi 
  Serial.println("Please insert memory card");
  delay(3000);
  //SD_init();
  #endif 


  // SD_init();
  // while(!SD_init()) {
  //   Serial.println("#1");
  // };// Initialize the SD function

}

void loop() {
  // Serial.println("x: "+String(digitalRead(xpin)));
  // Serial.println("y: "+String(digitalRead(ypin)));
  // Serial.println("button: "+String(digitalRead(button_pin)));

  int x = analogRead(xpin);
  int y = analogRead(ypin);
  int button_state = digitalRead(button_pin);
  // Serial.println("x: "+String(x));
  // Serial.println("y: "+String(y));
  // Serial.println("button: "+String(button_state));
  
  
  if(x < 10 && y < 10) {
    if(SD_init() != -1) {
      Serial.printf("The total size of the memory card is: %llu mb \n", SD.cardSize() / (1024 * 1024)); // "/ (1024 * 1024)" can be replaced ">> 20"
      Serial.printf("The total size of the file system is: %llu b \n", SD.totalBytes());
      Serial.printf("The file system has been used by: %llu b \n", SD.usedBytes());


      delay(3000);
      tft.setCursor(0, 0);
      tft.setTextSize(1);
      tft.fillScreen(TFT_BLACK);


      // tft.pushImage()
      // readFile(SD, "/file.txt");
      listDir(SD, "/", 0);
      // delay(3000);
    }else{
      tft.setCursor(0, 0);
      tft.setTextSize(2);
      // tft.println("абвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ");
      tft.fillScreen(TFT_BLACK);
      tft.setTextColor( color24to16(255,0,0) );
      tft.println("Хуйня не с монтировалось переделывай");


    }

  }


  else if(x >= 4080 && y < 10){
    tft.setCursor(0, 0);
    tft.setTextSize(1);
    tft.fillScreen(TFT_BLACK);
    listDir(SD, "/", 0);
  }

  else if(x >= 4080 && y >= 4080){
    file_is_open=0;
    // listDir(SD, "/", 0);
    printDir();
  } else if (y < 10 && x > 1800 && x < 1900){
    if(file_is_open==1) goUp();
    else{
      if (index_current_file-1 >= 0){
        index_current_file--;
        // index_start_page = index_current_file
        // 37
        // 37 % 30 = 7 
        // 37 / 30 = 1 -> 1*30 = 30+1

        // 25
        // 25 % 30 = 25
        // 25 / 30 = 0 

        printDir(index_current_file, int(index_current_file/30)*30);

        Serial.println("index_current_file: "+String(index_current_file));
        Serial.println("index_start_page: "+String(index_start_page));
      }


    }
    
    
    

  } else if (y > 4080 && x > 1800 && x < 1900) {
    if(file_is_open==1) goDown();
    else{
    
      if (index_current_file < count_files-1) { 
        index_start_page = int(index_current_file / 30)*30;



        index_current_file++;


        printDir(index_current_file, index_start_page);
      }


    }



  }else if (x <= 10 && y >= 4085) {
    tft.fillScreen(TFT_BLACK);
    tft.setCursor(0, 0);
    tft.setTextColor( color24to16(255,0,255) );
    tft.println("абвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ");
    tft.setTextSize(2);
    // tft.setTextColor( color24to16(255,0,0) );
    tft.println("каждый");
    // tft.setTextColor( color24to16(255,128,0) );
    tft.println("охотник");
    // tft.setTextColor( color24to16(255,255,0) );
    tft.println("желает");
    // tft.setTextColor( color24to16(0,255,0) );
    tft.println("знать");
    // tft.setTextColor( color24to16(0,255,255) );
    tft.println("где");
    // tft.setTextColor( color24to16(0,0,255) );
    
  }else if(button_state==0){
    openFile(index_current_file);
  }
  // delay(500);







}

int SD_init() {
  // Mount file system
  sdSPI.begin(SD_SCLK, SD_MISO, SD_MOSI, SD_CS);
  
  if (!SD.begin(SD_CS, sdSPI))
  {
    // if(!SD.begin()){
    Serial.println("Mounting card mount failed");
    return -1;
  }
  uint8_t cardType = SD.cardType();
 
  if (cardType == CARD_NONE)
  {
    Serial.println("Unconnected Memory Card");
    return 1;
  }
  else if (cardType == CARD_MMC)
  {
    Serial.println("Mount MMC card");
  }
  else if (cardType == CARD_SD)
  {
    Serial.println("Mounting the SDSC Card");
  }
  else if (cardType == CARD_SDHC)
  {
    Serial.println("Mount SDHC Card");
  }
  else
  {
    Serial.println("Mount unknown memory card");
  }
  return 1;
}



void listDir(fs::FS &fs, const char * dirname, uint8_t levels){
  Serial.printf("Listing directory: %s\n", dirname);

  File root = fs.open(dirname);
  if(!root){
    Serial.println("Failed to open directory");
    return;
  }
  if(!root.isDirectory()){
    Serial.println("Not a directory");
    return;
  }

  File file = root.openNextFile();
  tft.setTextColor( color24to16(0,255,0) );
  int acc = 0;
  while(file){
    
    if(file.isDirectory()){

      // String str = file.readString();
      // tft.println(str);

      Serial.print("DIR : ");
      tft.print("DIR: ");
      Serial.println(file.name());
      tft.println(file.name());

      buffer_dir_content[acc]=file.name();


      if(levels){
        listDir(fs, file.name(), levels -1);
      }
    } else {
      Serial.print("FILE: ");
      tft.print("FILE: ");
      Serial.print(file.name());
      tft.print(file.name());
      // Serial.print("SIZE: ");
      // tft.print("SIZE: ");
      Serial.println();
      tft.println();

      buffer_dir_content[acc]=file.name();

    }
    file = root.openNextFile();
    // file = root.getNextFileName()
    acc++;
  }
  count_files = acc;

}


String readFile(fs::FS &fs, const char * path){
  Serial.printf("Reading file: %s\n", path);

  File file = fs.open(path);
  if(!file){
    Serial.println("Failed to open file for reading");
    return "";
  }

  Serial.print("Read from file: ");
  while(file.available()){
    //tft.setTextColor( color24to16(255,0,255) );
    file_content = file.readString();
    
    
    //tft.println(file_content);
    
    // Serial.write(str);
  }
  file.close();

  return file_content;
}











