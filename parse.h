#ifndef PARSE_H
#define PARSE_H

#include <stdint.h>
#include <string.h>

// custom parser that assumes each line contains "<0-2> 0x<32b hex>"
static inline int read_line(const char** pp, const char* end, uint32_t* inst, uint32_t* addr) {
    const char* file_pos = *pp;
    if (file_pos >= end) {
        return 0; // stop file parsing
    }

    *inst = (uint32_t)(*file_pos - '0');
    if (*inst > 2) {
        return 0;
    }

    file_pos += 4; // skip the "# 0x"

    if (end - file_pos >= 16) {
        uint64_t read;
        memcpy(&read, file_pos, 8); // fancy unaligned read

        uint64_t nl_check = read ^ 0x0A0A0A0A0A0A0A0AULL; // '\n' converted to 00
        uint64_t cr_check = read ^ 0x0D0D0D0D0D0D0D0DULL; // '\r' converted to 00 
        uint64_t terminator_flags = (((nl_check - 0x0101010101010101ULL) & ~nl_check)
                                   | ((cr_check - 0x0101010101010101ULL) & ~cr_check))
                                   & 0x8080808080808080ULL;
        int hex_len = terminator_flags ? (int)(__builtin_ctzll(terminator_flags) >> 3) : 8; // # chars in addr

        //                  preserve 0-9, make A-F -> a-f   subtract '0'
        uint64_t nibbles = (read | 0x2020202020202020ULL) - 0x3030303030303030ULL;
        nibbles -= ((nibbles & 0x3030303030303030ULL) >> 4) * 13; // letters a-f -> 10-15

        // gather nibbles
        nibbles &= 0x0F0F0F0F0F0F0F0FULL; // clean up '\n' or etc stuff
        nibbles = ((nibbles << 4) | (nibbles >> 8))  & 0x00FF00FF00FF00FFULL;
        nibbles = ((nibbles << 8) | (nibbles >> 16)) & 0x0000FFFF0000FFFFULL;
        nibbles = (nibbles << 16) | (nibbles >> 32);

        // drop nibbles >= hex_len
        *addr = (uint32_t)(((uint64_t)(uint32_t)nibbles) >> (4 * (8 - hex_len)));

        file_pos += hex_len + 1; // skip hex + terminator
        if (file_pos[-1] == '\r' && file_pos < end && *file_pos == '\n') {
            ++file_pos; // tolerate CRLF
        }
        *pp = file_pos;
        return 1;
        // fallthrough
    }

    uint32_t x = 0;
    // this parser assumes the hex number only contains 0-9 and a-f and A-F
    while (file_pos < end) {
        unsigned char c = (unsigned char)*file_pos;
        if (c >= '0' && c <= '9') {
            x = (x << 4) + (c - '0');
        } else {
            c += 9;
            if (c & 16) { // if c is '\n' or '\r'
                break;
            }
            // c is A-F or a-f
            x = (x << 4) + (c & 15);
        }
        ++file_pos;
    }

    *addr = x;

    if (file_pos < end && *file_pos == '\r') {
        ++file_pos;
    }
    if (file_pos < end && *file_pos == '\n') {
        ++file_pos;
    }
    *pp = file_pos;

    return 1;
}

#endif
