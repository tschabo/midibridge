#pragma once

#include <cstdint>
#include <vector>
#include <utility>
#include <variant>

namespace midibridge
{
    constexpr uint8_t SEVEN_BIT_MASK = 0b01111111;
    constexpr uint8_t FOUR_BIT_MASK = 0b00001111;

    namespace message
    {
        /// @brief MIDI Control Change (CC) message.
        ///
        /// Represents a MIDI Control Change message consisting of a status byte,
        /// a control number, and a control value. The status byte is constructed
        /// by combining the base status for Control Change (0xB0) with the
        /// channel number (0-15). The control number and control value are both
        /// masked to fit within the 7-bit MIDI data byte range (0-127).
        class CC
        {
        private:
            constexpr static uint8_t STATE_CC = 0b10110000; ///< Base status byte for CC messages.

        public:
            /// @brief Construct a Control Change message.
            /// @param chanel MIDI channel (0-15). Masked to 4 bits.
            /// @param control Control number (0-127). Masked to 7 bits.
            /// @param value Control value (0-127). Masked to 7 bits.
            CC(uint8_t chanel, uint8_t control, uint8_t value);

            /// @brief default constructor for deserialization
            CC() = default;

            /// @brief Get the status byte.
            /// @return Status byte combining CC base and channel.
            uint8_t getState() const;

            /// @brief Get the control number.
            /// @return Control number (0-127).
            uint8_t getControl() const;

            /// @brief Get the control value.
            /// @return Control value (0-127).
            uint8_t getValue() const;

        private:
            uint8_t state;   ///< Status byte (CC base | channel).
            uint8_t control; ///< Control number (0-127).
            uint8_t value;   ///< Control value (0-127).
        };

        /// @brief MIDI Note On/Off message.
        ///
        /// Represents a MIDI Note On or Note Off message consisting of a status
        /// byte, a note number, and a velocity value. The status byte is
        /// determined by the note command (On/Off) combined with the channel
        /// number (0-15). The note number and velocity are masked to fit within
        /// the 7-bit MIDI data byte range (0-127).
        class Note
        {
        public:
            /// @brief default constructor for deserialization
            Note() = default;

            /// @brief Note command (On or Off).
            enum class Command : uint8_t
            {
                Undefined = 0,    ///< Undefined command (default).
                Off = 0b10000000, ///< Note Off status (0x80).
                On = 0b10010000   ///< Note On status (0x90).
            };

            /// @brief Construct a Note message.
            /// @param chanel MIDI channel (0-15). Masked to 4 bits.
            /// @param cmd Note command (On or Off).
            /// @param note MIDI note number (0-127). Masked to 7 bits.
            /// @param velocity Note velocity (0-127). Masked to 7 bits.
            Note(uint8_t chanel, Command cmd, uint8_t note, uint8_t velocity);

            /// @brief Get the status byte.
            /// @return Status byte combining note command and channel.
            uint8_t getState() const;

            /// @brief Get the note number.
            /// @return MIDI note number (0-127).
            uint8_t getNote() const;

            /// @brief Get the velocity value.
            /// @return Note velocity (0-127).
            uint8_t getVelocity() const;

            Command getCommand() const
            {
                const auto s = state & 0b11110000;
                if (s != std::to_underlying(Command::Off) && s != std::to_underlying(Command::On))
                    return Command::Undefined;
                return static_cast<Command>(s);
            }

        private:
            uint8_t state;    ///< Status byte (note command | channel).
            uint8_t note;     ///< MIDI note number (0-127).
            uint8_t velocity; ///< Note velocity (0-127).
        };

        class Sysex
        {
        };

        using Message = std::variant<CC, Note, Sysex>; // the order of the types in the variant is important for serialization

    }
}
