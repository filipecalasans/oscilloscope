#ifndef PACKETS_H
#define PACKETS_H

#include <stdint.h>

// Packet type definitions
enum PacketType {
    CMD_EXECUTE        = 0x01,
    CMD_PROBE          = 0x02,
    CMD_PROBE_CHANNELS = 0x03,
    DATA_SAMPLES       = 0x04
};

// Magic byte for packet validation
#define PACKET_MAGIC    0xAA

// Maximum payload sizes
#define MAX_CMD_PAYLOAD     64
#define MAX_SAMPLES_PAYLOAD 256
#define MAX_CHANNEL_NAME    32

// Ensure structs are packed (no padding)
#pragma pack(push, 1)

/**
 * Common packet header
 */
typedef struct {
    uint8_t  magic;      // Magic byte for sync (PACKET_MAGIC)
    uint8_t  type;       // Packet type (CMD_EXECUTE, CMD_PROBE, CMD_PROBE_CHANNELS, DATA_SAMPLES)
    uint16_t length;     // Payload length in bytes
    uint16_t sequence;   // Sequence number for ordering/acknowledgment
} packet_header_t;


/**
 * CMD_EXECUTE packet
 * Used to execute a specific command on the embedded device
 */
typedef struct {
    packet_header_t header;
    uint8_t  command_id;                    // Command identifier
    uint8_t  param_count;                   // Number of parameters
    union {
        uint8_t  reserved[MAX_CMD_PAYLOAD]; // Command parameters
    };
    uint16_t checksum;                      // CRC16 or simple checksum
} cmd_execute_packet_t;

/**
 * CMD_PROBE packet
 * Used to request or report the current state of the device
 */
typedef struct {
    packet_header_t header;
    uint8_t  state_flags;                   // State flags (bit field)
    uint8_t  error_code;                    // Last error code (0 = no error)
    uint16_t status_word;                   // General status word
    uint32_t timestamp;                     // Timestamp in milliseconds
    uint8_t  reserved[4];                   // Reserved for future use
    uint16_t checksum;                      // CRC16 or simple checksum
} cmd_probe_packet_t;

/**
 * Channel information structure
 * Describes a single channel's capabilities
 */
typedef struct {
    char     name[MAX_CHANNEL_NAME];        // Human readable channel name
    uint32_t min_freq;                      // Minimum frequency in Hz (0 if not specified)
    uint32_t max_freq;                      // Maximum frequency in Hz (0 if not specified)
    float    min_val;                       // Minimum voltage/value (0.0 if not specified)
    float    max_val;                       // Maximum voltage/value (0.0 if not specified)
    uint8_t  channel_id;                    // Channel identifier
} channel_info_t;

/**
 * CMD_PROBE_CHANNELS packet
 * Used to probe available channels and their capabilities
 */
typedef struct {
    packet_header_t header;
    uint8_t  num_channels;                  // Number of channels in this packet
    uint8_t  total_channels;                // Total number of channels on device
    uint8_t  reserved[2];                   // Reserved for alignment
    channel_info_t channels[4];             // Channel information (up to 4 per packet)
    uint16_t checksum;                      // CRC16 or simple checksum
} cmd_probe_channels_packet_t;

/**
 * DATA_SAMPLES packet
 * Used to transmit sample data from the oscilloscope
 */
typedef struct {
    packet_header_t header;
    uint32_t sample_rate;                   // Sample rate in Hz
    uint16_t num_samples;                   // Number of samples in this packet. Samples are inteleaved by default.
    uint8_t  channel_mask;                  // Active channels (bit field)
    uint8_t  data_format;                   // Data format (0=uint8, 1=uint16, etc.)
    uint8_t  samples[MAX_SAMPLES_PAYLOAD];  // Sample data
    uint16_t checksum;                      // CRC16 or simple checksum
} data_samples_packet_t;

/**
 * Generic packet union for easier handling
 */
typedef union {
    packet_header_t              header;
    cmd_execute_packet_t         cmd_execute;
    cmd_probe_packet_t           cmd_probe;
    cmd_probe_channels_packet_t  cmd_probe_channels;
    data_samples_packet_t        data_samples;
    uint8_t                      raw[sizeof(cmd_probe_channels_packet_t)];
} packet_t;

#pragma pack(pop)

// Helper functions declarations (implement in packets.c)
uint16_t calculate_checksum(const uint8_t *data, uint16_t length);
int validate_packet(const packet_t *packet);
void init_packet_header(packet_header_t *header, uint8_t type, uint16_t length, uint16_t sequence);

#endif // PACKETS_H
