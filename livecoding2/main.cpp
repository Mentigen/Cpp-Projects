#include <iostream>
#include <ctime>
#include <unordered_map>
#include <optional>
#include <stdexcept>
#include <set>

enum EEventPriority : uint8_t {
    MINOR = 0,
    MIDLE,
    MAJOR
};

struct EventKey {
    EEventPriority priority;
    std::time_t timestamp;

    bool operator<(const EventKey& other) const {
        return priority < other.priority || 
               (priority == other.priority && timestamp < other.timestamp);
    }

    bool operator==(const EventKey& other) const {
        return priority == other.priority && timestamp == other.timestamp;
    }
};

namespace std {
    template<>
    struct hash<EventKey> {
        size_t operator()(const EventKey& key) const {
            return hash<int>()((int)key.priority) ^ hash<std::time_t>()(key.timestamp);
        }
    };
}

class EventStorage {
    std::unordered_map<EventKey, std::string> eventsMap;
    std::set<EventKey> orderedKeys;

public:
    void AddEvent(const EventKey& key, const std::string& value) {
        auto it = eventsMap.find(key);
        if (it != eventsMap.end()) {
            it->second = value;
        } else {
            eventsMap[key] = value;
            orderedKeys.insert(key);
        }
    }

    std::optional<std::string> FindEvent(const EventKey& key) const {
        auto it = eventsMap.find(key);
        return it != eventsMap.end() ? std::optional<std::string>(it->second) : std::nullopt;
    }

    std::string LowestEvent() const {
        if (eventsMap.empty()) throw std::runtime_error("No events");
        return eventsMap.at(*orderedKeys.begin());
    }

    std::string HighestEvent() const {
        if (eventsMap.empty()) throw std::runtime_error("No events");
        return eventsMap.at(*orderedKeys.rbegin());
    }

    void RemoveEvent(const EventKey& key) {
        auto it = eventsMap.find(key);
        if (it != eventsMap.end()) {
            eventsMap.erase(it);
            orderedKeys.erase(key);
        }
    }
};

int main(int, char**){
    EventStorage storage;

    storage.AddEvent(
        {MAJOR, std::time(NULL) - 1}, "First Major Event"
    );

    storage.AddEvent(
        {MAJOR, std::time(NULL)}, "Second Major Event"
    );

    storage.AddEvent(
        {MINOR, std::time(NULL)}, "Minor Event");

    auto event = storage.FindEvent(EventKey{MAJOR, std::time(NULL) - 1});
    if (event) {
        std::cout << *event << std::endl;
    }

    std::cout << storage.LowestEvent() << std::endl;

    std::cout << storage.HighestEvent() << std::endl;

    storage.RemoveEvent(EventKey{MAJOR, std::time(NULL)});

    storage.RemoveEvent(EventKey{MINOR, std::time(NULL)});

    std::cout << storage.LowestEvent() << std::endl;
    std::cout << storage.HighestEvent() << std::endl;

    return 0;
}