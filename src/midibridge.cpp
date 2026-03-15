#include "midibridge.hpp"
#include "msgpack.hpp"
#include <nlohmann/json.hpp>

namespace midibridge::message
{

    CC::CC(uint8_t chanel, uint8_t control, uint8_t value)
        : state(STATE_CC + (chanel & FOUR_BIT_MASK)), control(control & SEVEN_BIT_MASK), value(value & SEVEN_BIT_MASK) {}

    uint8_t CC::getState() const { return state; }
    uint8_t CC::getControl() const { return control; }
    uint8_t CC::getValue() const { return value; }

    void to_json(nlohmann::json &j, const CC &cc)
    {
        j = nlohmann::json{{"state", cc.getState()}, {"control", cc.getControl()}, {"value", cc.getValue()}};
    }

    void from_json(const nlohmann::json &j, CC &cc)
    {
        cc = CC(j.at("state").get<uint8_t>(), j.at("control").get<uint8_t>(), j.at("value").get<uint8_t>());
    }

    Note::Note(uint8_t chanel, Command cmd, uint8_t note, uint8_t velocity)
        : state(std::to_underlying(cmd) + (chanel & FOUR_BIT_MASK)), note(note & SEVEN_BIT_MASK), velocity(velocity & SEVEN_BIT_MASK) {}

    uint8_t Note::getState() const { return state; }
    uint8_t Note::getNote() const { return note; }
    uint8_t Note::getVelocity() const { return velocity; }

    void to_json(nlohmann::json &j, const Note &note)
    {
        j = nlohmann::json{{"state", note.getState()}, {"note", note.getNote()}, {"velocity", note.getVelocity()}};
    }

    void from_json(const nlohmann::json &j, Note &note)
    {
        note = Note(j.at("state").get<uint8_t>(), static_cast<Note::Command>(j.at("state").get<uint8_t>() & 0b11110000), j.at("note").get<uint8_t>(), j.at("velocity").get<uint8_t>());
    }

    void from_json(const nlohmann::json &j, Sysex &sysex)
    {
        // For now, we have no data to deserialize for Sysex messages.
        // This function is defined to allow deserialization of the Message variant without errors.
        // In a real implementation, you would parse the JSON to populate the Sysex object accordingly.
        (void)j;     // Suppress unused parameter warning
        (void)sysex; // Suppress unused parameter warning
    }

    void to_json(nlohmann::json &j, const Sysex &sysex)
    {
        // For now, we have no data to serialize for Sysex messages.
        // This function is defined to allow serialization of the Message variant without errors.
        // In a real implementation, you would convert the Sysex object into a JSON representation accordingly.
        (void)j;     // Suppress unused parameter warning
        (void)sysex; // Suppress unused parameter warning
    }

    void to_json(nlohmann::json &j, Message const &m)
    {
        std::visit([&j, &m](const auto &msg)
                   { j = nlohmann::json{{"index", m.index(), "variant", msg}}; }, m);
    }

    template <size_t N, typename... Args>
    void deserialize(std::variant<Args...> &v, const nlohmann::json &j)
    {
        static_assert(std::is_same_v<std::variant<Args...>, Message>, "deserialize can only be used with the Message variant");
        if (N == j.at("index").get<int>())
        {
            std::variant_alternative_t<N, std::variant<Args...>> temp;
            from_json(j.at("variant"), temp);
            v = std::variant_alternative_t<N, std::variant<Args...>>{temp};
            return;
        }

        if (N + 1 >= sizeof...(Args))
        {
            throw std::runtime_error("Invalid variant index in JSON");
            return;
        }
        return deserialize<N + ((N + 1) < sizeof...(Args) ? 1 : 0)>(v, j);
    }

    void from_json(const nlohmann::json &j, Message &m)
    {
        deserialize<0>(m, j);
    }
}