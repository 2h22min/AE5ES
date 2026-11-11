#include <MultiFunctionShield.h>

// create object of the shield
MultiFunctionShield MFS;

void setup() {
 // initialize the shield
 MFS.begin();
 // show some number on the display
 MFS.Display(1234);
}

void loop()
{

}
