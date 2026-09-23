/* Basic principles of MCU: Lecture 1
  1. Name the basic parts of a microcontroller.
Processor, memory, system clock and peripherals.
  2. Describe the 3 buses that are found in microcontrollers (and computers).
The address bus transports the memory address to read/write, 
the data bus transports data processed and used by programs, 
and the control bus is used to inform about the processor 
operation (read or write mode) or errors on subdevices.
  3. Explain what is an instruction and what is a program.
An instruction is a command for the processor to do an operation, 
and a program is composed of a sequence of instructions.
  4. Describe the difference between a microcontroller and a microprocessor.
The microcontroller contains all the basic parts mentioned in a single chip,
a microprocessor chip only has the processor part.
  5. Explain the advantages of using a microcontroller compared to dedicated electronics.
The advantage is that the functionality is determined by the software instead 
of the hardware, allowing it to be changed more easily.
*/

const int LED_PIN = 13;

void setup() {
  // put your setup code here, to run once:
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  delay(300);
  digitalWrite(LED_PIN, LOW);
  delay(200);
}

void loop() {
  // // put your main code here, to run repeatedly:
  digitalWrite(LED_PIN, 1);
  delay(14);
  digitalWrite(LED_PIN, 0);
  delay(14);
}
