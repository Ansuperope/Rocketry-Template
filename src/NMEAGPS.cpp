/**
 * @file NMEAGPS.cpp
 * @author your name (you@domain.com)
 * @brief implmentation details of NMEAGPS functions
 */
#include "NMEAGPS.h"

/**
 * @brief initalize everything to empty and false 
 * @param ser serial gps is connected to
 */
NMEAGPS::NMEAGPS(HardwareSerial &ser) {
    _serial = &ser;
    _bufferIndex = 0;
    _available = false;

    _buffer[0] = '\0';
    _sentence[0] = '\0';
} // END NMEAGPS::NMEAGPS(HardwareSerial &ser)

/**
 * @brief Basic NMEA checksum validation
 * @param string nmea sentence to check
 * @return returns if valid or not
 */
bool NMEAGPS::validateChecksum(const char *string) {

    // Make sure the sentence is long enough
    if (strlen(string) < 6) {
        return false;
    }

    // NMEA sentences must start with '$'
    if (string[0] != '$') {
        return false;
    }

    // Find the '*'
    const char *starPointer = strchr(string, '*');

    // Make sure '*' was found, if not return false
    if (starPointer == nullptr) {
        return false;
    }

    // Find position of '*'
    size_t star = starPointer - string;

    // Make sure there are two characters after '*'
    if (star + 2 >= strlen(string)) {
        return false;
    }

    // Calculate checksum
    uint8_t sum = 0;

    for (size_t i = 1; i < star; i++) {
        sum ^= (uint8_t)string[i];
    }

    // Get the two hexadecimal checksum characters
    char h1 = string[star + 1];
    char h2 = string[star + 2];

    // Lambda function: Convert hexadecimal character to number
    auto hexVal = [](char c) -> int {

        // convert num characters to numbers
        if (c >= '0' && c <= '9') {
            return c - '0';
        }

        // convert upper case to numbers
        if (c >= 'A' && c <= 'F') {
            return 10 + (c - 'A');
        }

        // convert lower case letters to numbers
        if (c >= 'a' && c <= 'f') {
            return 10 + (c - 'a');
        }

        // used to exit out of lambda function
        return -1;
    }; // END auto hexVal = [](char c) -> int

    int v1 = hexVal(h1);
    int v2 = hexVal(h2);

    // Invalid hexadecimal characters
    if (v1 < 0 || v2 < 0) {
        return false;
    } // END if (v1 < 0 || v2 < 0)

    // Combine the two hexadecimal characters
    uint8_t expected = (uint8_t)((v1 << 4) | v2);

    // Compare calculated checksum to received checksum
    return sum == expected;
} // END bool NMEAGPS::validateChecksum(const char *s)


/**
 * @brief initalizes serial
 * @param baud the baud rate the serial runs at
 */
void NMEAGPS::begin(unsigned long baud) {
    _serial->begin(baud);
} // END void NMEAGPS::begin(unsigned long baud)

/**
 * @brief reads the gps
 * @return nothing, only forms sentences
 */
void NMEAGPS::update() {
    while (_serial->available()) {

        char c = _serial->read();

        // Start of a new NMEA sentence
        if (c == '$') {

            _bufferIndex = 0;

            _buffer[_bufferIndex] = '$';
            _bufferIndex++;

            continue;
        } // END if (c == '$')

        // End of a sentence
        if (c == '\n') {

            // End the C-string
            _buffer[_bufferIndex] = '\0';

            // Check that the sentence is valid
            if (validateChecksum(_buffer)) {

                strcpy(_sentence, _buffer);
                _available = true;
            } // END 

            // Get ready for the next sentence
            _bufferIndex = 0;
            _buffer[0] = '\0';

        } // END if (c == '\n')
        else {
            // Add character to the sentence
            if (_bufferIndex < SIZE_NMEA_SENT - 1) {
                _buffer[_bufferIndex] = c;
                _bufferIndex++;
            } // END  if (_bufferIndex < SIZE_NMEA_SENT - 1) 
        } // END else

    } // END while (_serial->available())
} // END void NMEAGPS::update()

/**
 * @brief checks if there is anything to get from gps / new nmea sentence
 * @return true if theres something, false if nothing
 */
bool NMEAGPS::available() {
    return _available;
} // END bool NMEAGPS::available()

/**
 * @brief returns fully formed string to user
 * @return string we created
 */
bool NMEAGPS::read(char *destination) {
    // HAVE A FULL COMPLETE SENTENCE TO GIVE THE USER
    if (_available == true) {
        // COPY SENTENCE
        strcpy(destination, _sentence);

        // REST
        _available = false;
        return true;

    } // END if (_available == true)
    // CANNOT GIVE USER SENTENCE
    else {
        return false;
    } // END else
} // END String NMEAGPS::read()


/**
 * get specific type of sentence
 */