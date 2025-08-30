#include "number.h"

const uint8_t LOW_BITS = 0x7F;
const uint8_t HIGH_BIT = 0x80;
const uint8_t LAST_BIT = 0x01;

void SetSignificantBitsFromValue(uint239_t& result, uint32_t value) {
    int byte_index = 34;
    while (value > 0 && byte_index >= 0) {
        uint8_t byte_value = value & LOW_BITS;
        result.data[byte_index] = (result.data[byte_index] & HIGH_BIT) | byte_value;
        value >>= 7;
        --byte_index;
    }
}

int Compare(const uint239_t& lhs, const uint239_t& rhs) {
    for (int i = 0; i < 35; ++i) {
        uint8_t l_byte = lhs.data[i] & LOW_BITS;
        uint8_t r_byte = rhs.data[i] & LOW_BITS;
        if (l_byte != r_byte) {
            return (l_byte > r_byte) ? 1 : -1;
        }
    }
    return 0;
}

void Subtract(uint239_t& lhs, const uint239_t& rhs) {
    int16_t borrow = 0;
    for (int i = 34; i >= 0; --i) {
        int16_t temp = (lhs.data[i] & LOW_BITS) - (rhs.data[i] & LOW_BITS) - borrow;
        if (temp < 0) {
            temp += 128;
            borrow = 1;
        } else {
            borrow = 0;
        }
        lhs.data[i] = (lhs.data[i] & HIGH_BIT) | (temp & LOW_BITS);
    }
}

void SetBit(uint239_t& value, int position) {
    if (position < 0 || position >= 245) return;
    int byte_index = position / 7;
    int bit_index = 6 - (position % 7);
    value.data[byte_index] |= (1 << bit_index);
}

void SetHighBits(uint239_t& result, uint64_t shift) {
    for(int i = 0; i < 35; ++i) {
        result.data[i] &= LOW_BITS;
    }

    for(int i = 0; i < 35; ++i) {
        if(shift & (1ULL << (34 - i))) {
            result.data[i] |= HIGH_BIT;
        }
    }
}

void ClearHighBits(uint239_t& result, const uint239_t& value) {
    for (int i = 0; i < 35; i++) {
        result.data[i] = value.data[i] & LOW_BITS;
    }
}

uint64_t GetShift(const uint239_t& value) {
    uint64_t shift = 0;

    for (int i = 0; i < 35; i++) {
        shift = (shift << 1) | ((value.data[i] & HIGH_BIT) ? 1 : 0);
    }
    return shift % 245;
}

void CircularShiftLeft(uint239_t& value, uint32_t shift) {
    uint8_t bits[245] = {0};
    int index_bit = 0;

    for (int i = 0; i < 35; ++i) {
        uint8_t byte = value.data[i] & LOW_BITS;
        for (int bit = 6; bit >= 0; --bit) {
            bits[index_bit++] = (byte >> bit) & LAST_BIT;
        }
    }

    uint8_t shifted_bits[245] = {0};
    uint32_t effective_shift = shift % 245;
    for (int i = 0; i < 245; ++i) {
        shifted_bits[i] = bits[(i + effective_shift) % 245];
    }

    index_bit = 0;
    for (int i = 0; i < 35; ++i) {
        uint8_t new_byte = 0;
        for (int bit = 6; bit >= 0; --bit) {
            new_byte |= shifted_bits[index_bit++] << bit;
        }
        value.data[i] = (value.data[i] & HIGH_BIT) | new_byte;
    }
}

void CircularShiftRight(uint239_t& value, uint32_t shift) {
    uint8_t bits[245] = {0};
    int index_bit = 0;

    for (int i = 0; i < 35; ++i) {
        uint8_t byte = value.data[i] & LOW_BITS;
        for (int bit = 6; bit >= 0; --bit) {
            bits[index_bit++] = (byte >> bit) & LAST_BIT;
        }
    }

    uint8_t shifted_bits[245] = {0};
    uint32_t effective_shift = shift % 245;
    for (int i = 0; i < 245; ++i) {
        shifted_bits[i] = bits[(i + (245 - effective_shift)) % 245];
    }

    index_bit = 0;
    for (int i = 0; i < 35; ++i) {
        uint8_t new_byte = 0;
        for (int bit = 6; bit >= 0; --bit) {
            new_byte |= shifted_bits[index_bit++] << bit;
        }
        value.data[i] = (value.data[i] & HIGH_BIT) | new_byte;
    }
}

uint239_t ZeroShift(const uint239_t& value) {
    uint239_t result{};
    uint32_t shift = static_cast<uint32_t>(GetShift(value));

    ClearHighBits(result, value);

    if (shift > 0) {
        CircularShiftRight(result, shift);
    }

    return result;
}

void ApplyShift(uint239_t& result, uint64_t shift) {
    SetHighBits(result, shift);
    if (shift > 0) {
        CircularShiftLeft(result, static_cast<uint32_t>(shift));
    }
}

void MultiplyBy10(uint239_t& value) {
    uint16_t carry = 0;
    for (int i = 34; i >= 0; --i) {
        uint16_t temp = ((value.data[i] & LOW_BITS) * 10) + carry;
        value.data[i] = (value.data[i] & HIGH_BIT) | (temp & LOW_BITS);
        carry = temp >> 7;
    }
}

void AddDigit(uint239_t& value, uint8_t digit) {
    uint16_t carry = digit;
    for (int i = 34; i >= 0 && carry > 0; --i) {
        uint16_t temp = (value.data[i] & LOW_BITS) + carry;
        value.data[i] = (value.data[i] & HIGH_BIT) | (temp & LOW_BITS);
        carry = temp >> 7;
    }
}

struct NormalizedOperands {
    uint239_t lhs_unshifted;
    uint239_t rhs_unshifted;
    uint64_t new_shift;
};

NormalizedOperands NormalizeOperands(const uint239_t& lhs, const uint239_t& rhs, bool is_addition = true) {
    NormalizedOperands operands;
    uint64_t shift1 = GetShift(lhs);
    uint64_t shift2 = GetShift(rhs);
    
    if (is_addition) {
        operands.new_shift = (shift1 + shift2) % 245;
    } else {
        int64_t temp_shift = static_cast<int64_t>(shift1) - static_cast<int64_t>(shift2);
        if (temp_shift < 0) {
            operands.new_shift = (temp_shift % 245 + 245) % 245;
        } else {
            operands.new_shift = temp_shift % 245;
        }
    }
    
    operands.lhs_unshifted = ZeroShift(lhs);
    operands.rhs_unshifted = ZeroShift(rhs);
    
    return operands;
}

uint239_t FromInt(uint32_t value, uint32_t shift) {
    uint239_t result{};

    SetSignificantBitsFromValue(result, value);
    SetHighBits(result, shift);

    if (shift > 0) {
        CircularShiftLeft(result, shift);
    }

    return result;
}

uint239_t FromString(const char* str, uint32_t shift) {
    uint239_t result{};

    while (*str != '\0') {
        char ch = *str++;
        if (ch >= '0' && ch <= '9') {
            uint8_t digit = ch - '0';
            MultiplyBy10(result);
            AddDigit(result, digit);
        }
    }

    if (shift > 0) {
        CircularShiftLeft(result, shift);
    }

    SetHighBits(result, shift);

    return result;
}

uint239_t operator+(const uint239_t& lhs, const uint239_t& rhs) {
    uint239_t result{};

    NormalizedOperands operands = NormalizeOperands(lhs, rhs, true);

    uint16_t carry = 0;
    for(int i = 34; i >= 0; --i) {
        uint16_t sum = (operands.lhs_unshifted.data[i] & LOW_BITS) +
                       (operands.rhs_unshifted.data[i] & LOW_BITS) +
                       carry;
        result.data[i] = sum & LOW_BITS;
        carry = sum >> 7;
    }

    ApplyShift(result, operands.new_shift);

    return result;
}

uint239_t operator-(const uint239_t& lhs, const uint239_t& rhs) {
    uint239_t result{};

    NormalizedOperands operands = NormalizeOperands(lhs, rhs, false);

    int16_t borrow = 0;
    for (int i = 34; i >= 0; --i) {
        int16_t temp = (operands.lhs_unshifted.data[i] & LOW_BITS) -
                      (operands.rhs_unshifted.data[i] & LOW_BITS) -
                      borrow;
        if (temp < 0) {
            temp += 128;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.data[i] = temp & LOW_BITS;
    }

    ApplyShift(result, static_cast<uint64_t>(operands.new_shift));

    if (borrow != 0) {
        for (int i = 0; i < 35; i++) {
            result.data[i] = 0;
        }
        SetHighBits(result, 0);
    }

    return result;
}

uint239_t operator*(const uint239_t& lhs, const uint239_t& rhs) {
    uint239_t result{};

    NormalizedOperands operands = NormalizeOperands(lhs, rhs, true);

    for (int i = 34; i >= 0; --i) {
        uint8_t lhs_byte = operands.lhs_unshifted.data[i] & LOW_BITS;
        uint16_t carry = 0;
        for (int j = 34; j >= 0; --j) {
            int k = i + j - 34;
            if (k < 0) continue;

            uint8_t rhs_byte = operands.rhs_unshifted.data[j] & LOW_BITS;
            uint16_t temp = (lhs_byte * rhs_byte) + (result.data[k] & LOW_BITS) + carry;

            result.data[k] = (result.data[k] & HIGH_BIT) | (temp & LOW_BITS);
            carry = temp >> 7;
        }
    }

    ApplyShift(result, operands.new_shift);

    return result;
}

uint239_t operator/(const uint239_t& lhs, const uint239_t& rhs) {
    if (rhs == uint239_t()) {
        std::cerr << "Division by zero!" << std::endl;
        return uint239_t();  
    }

    uint64_t shift1 = GetShift(lhs);
    uint64_t shift2 = GetShift(rhs);
    int64_t new_shift = shift1 - shift2;
    if (new_shift < 0) {
        new_shift = (new_shift % 245 + 245) % 245;
    } else {
        new_shift = new_shift % 245;
    }

    uint239_t lhs_unshifted = ZeroShift(lhs);
    uint239_t rhs_unshifted = ZeroShift(rhs);


    uint239_t result{};
    uint239_t remainder = lhs_unshifted;
    uint239_t divisor = rhs_unshifted;

    int shift_positions = 0;

    while (Compare(divisor, remainder) <= 0 && shift_positions < 244) {
        CircularShiftLeft(divisor, 1);
        ++shift_positions;
    }

    if (shift_positions > 0) {
        CircularShiftRight(divisor, 1);
        --shift_positions;
    }

    for (int i = shift_positions; i >= 0; --i) {
        if (Compare(remainder, divisor) >= 0) {
            Subtract(remainder, divisor);
            SetBit(result, 244 - i);
        }
        CircularShiftRight(divisor, 1);
    }

    ApplyShift(result, static_cast<uint64_t>(new_shift));

    return result;
}

bool operator==(const uint239_t& lhs, const uint239_t& rhs) {
    uint239_t lhs_unshifted = ZeroShift(lhs);
    uint239_t rhs_unshifted = ZeroShift(rhs);
    for (int i = 0; i < 35; i++) {
        if (lhs_unshifted.data[i] != rhs_unshifted.data[i]) {
            return false;
        }
    }
    return true;
}

bool operator!=(const uint239_t& lhs, const uint239_t& rhs) {
    return !(lhs == rhs);
}

bool operator>=(const uint239_t& lhs, const uint239_t& rhs) {
    return Compare(lhs, rhs) >= 0;
}

bool operator<=(const uint239_t& lhs, const uint239_t& rhs) {
    return Compare(lhs, rhs) <= 0;
}

bool operator<(const uint239_t& lhs, const uint239_t& rhs) {
    return Compare(lhs, rhs) < 0;
}

bool operator>(const uint239_t& lhs, const uint239_t& rhs) {
    return Compare(lhs, rhs) > 0;
}

std::ostream& operator<<(std::ostream& stream, const uint239_t& value) {
    for (int i = 0; i < 35; ++i) {
        uint8_t byte = value.data[i];
        for (int bit = 7; bit >= 0; --bit) {
            stream << ((byte >> bit) & LAST_BIT);
        }
        if (i != 34) {
            stream << " ";
        }
    }

    return stream;
}
