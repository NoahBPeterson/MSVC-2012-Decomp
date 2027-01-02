#pragma once
// The levels of the warnings that the user has set, one table for each module.
struct WarningSetting {
    short number;
    short level;
};
class WARNING_TABLE {
public:
    WarningSetting entries[631];
};
