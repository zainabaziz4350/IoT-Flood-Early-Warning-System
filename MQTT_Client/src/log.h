// Enable or disable logging by defining or undefining this macro
#define ENABLE_LOGGING

#ifdef ENABLE_LOGGING

// Macro for logMessage
#define LOG_MESSAGE(timestamp, message, status)                                               \
    {                                                                                         \
        const int tsWidth = 8;                                                                \
        const int msgWidth = 40;                                                              \
        const int dotsWidth = 40;                                                             \
        int messageLength = strlen(message);                                                  \
        int dotsCount = dotsWidth - messageLength - 2;                                        \
        String dots = "";                                                                     \
        for (int i = 0; i < dotsCount; i++)                                                   \
        {                                                                                     \
            dots += ".";                                                                      \
        }                                                                                     \
        Serial.printf("[%*d] %s %s %s\n", tsWidth, timestamp, message, dots.c_str(), status); \
    }

#else

// If logging is disabled, define LOG_MESSAGE as an empty macro
#define LOG_MESSAGE(timestamp, message, status)

#endif