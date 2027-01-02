// A signature as the metadata has it: its length and its bytes.
#pragma once

struct tagCORSIG {
    unsigned length;                       // 0x0
    unsigned char data[1];                 // 0x4: length bytes
};
