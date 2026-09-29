/**
 * @file NMEAGPS.h
 * @brief function signatures for NMEAGPS
 */
#pragma once
#include <Arduino.h>
class NMEAGPS {
  private:
    static constexpr const uint16_t SIZE_NMEA_SENT = 120;  // (max) length of nmea sentences

    uint16_t _bufferIndex;           // where next character goes
    HardwareSerial* _serial;         // serial gps is connected to
    char _buffer[SIZE_NMEA_SENT];    // string used for constructing sentences
    char _sentence[SIZE_NMEA_SENT];  // fully constructed nmea sentence

    bool _available;                 // checks if there is any new sentence

    /**
    * @brief Basic NMEA checksum validation
    * @param string nmea sentence to check
    * @return returns if valid or not
    */
    bool validateChecksum(const char *s);

  public:
    /**
     * @brief Constructor, connecting gps to microcontroller
     * @param ser serial gps is connected to
     */
    NMEAGPS(HardwareSerial &ser);

    /**
    * @brief initalizes serial. Created for consistent interface
    * @param baud the baud rate the serial runs at
    */
    void begin(unsigned long baud);

    /**
    * @brief only forms nmea sentences, uses validateChecksum to check
    * if valid 
    */
    void update();

    /**
    * @brief getter function for avaliable variable 
    */
    bool available();

    /**
    * @brief returns fully formed string to user
    * @return returns true or false if 
    */
    bool read(char *destination);
};