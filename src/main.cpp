#include <Arduino.h>
#include <FastLED.h>
#define BROCHE_ATOM_FIL_BLANC 32
#define BROCHE_ATOM_FIL_JAUNE 26
#define BROCHE_ATOM_BOUTON 39
#define BROCHE_ATOM_PIXEL 27
//CRGB keyPixel;
CRGB monPixel;


#include <M5_PbHub.h>
M5_PbHub myPbHub;

#define KEY_CHANNEL 0 /*pas nécéssaire*/


void setup() {
  // Initialiser FastLED pour contrôler le pixel RGB du M5Stack Key Unit
  //FastLED.addLeds< WS2812, BROCHE_ATOM_FIL_JAUNE , GRB >(&keyPixel, 1);
  //pinMode( BROCHE_ATOM_FIL_BLANC , INPUT);

  FastLED.addLeds< WS2812, BROCHE_ATOM_PIXEL, GRB >(&monPixel, 1);
  pinMode( BROCHE_ATOM_BOUTON, INPUT);

  Wire.begin();
  myPbHub.begin();
  myPbHub.setPixelCount(KEY_CHANNEL , 1 );


}

void loop() {

  //int maLectureKey = digitalRead (BROCHE_ATOM_FIL_BLANC);
  int maLectureKey = myPbHub.digitalRead( KEY_CHANNEL );

  if(maLectureKey == 0 ){
    //si bouton appuyer (valeur 0)
    //keyPixel = CRGB( 255, 255, 0);
    myPbHub.setPixelColor( KEY_CHANNEL , 0 , 255 ,255 ,0 );

  }else{
    //keyPixel = CRGB(0 ,0 ,0 );
    myPbHub.setPixelColor( KEY_CHANNEL, 0 , 0 ,0 ,0  );
  }

  int maLectureBouton = digitalRead (BROCHE_ATOM_BOUTON);
  if(maLectureBouton == 0){
    monPixel = CRGB( 255, 255, 0);
  }else{
    monPixel = CRGB(0 ,0 ,0 );
  }

  FastLED.show();
  //fastled show pas besoin avec pbHub 
  delay(100);
}

