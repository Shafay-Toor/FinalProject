#include "Validator.h"

bool Validator::isValidId(int id)
{
    return id > 0;
}
bool Validator::isValidContact(const char* contact)
{
    if (StrLen(contact) != 11) {
        return false;
    }
    for (int i = 0; i < 11; i++) {
        if (contact[i] < '0' || contact[i] > '9') {
            return false;
        }
    }
    return true;
}

bool Validator::isValidPass(const char* password)
{
    return StrLen(password) >= 6;
}

bool Validator::isPositiveNum(float num)
{
    return num > 0;
}

bool Validator::isValidTime(const char* slot)
{
    const char* slots[8] = { "09:00","10:00","11:00","12:00","13:00","14:00","15:00","16:00" };
    for (int i = 0; i < 8; i++) {
        if (StrEqual(slot, slots[i])) {
            return true;
        }
    }
    return false;
}

bool Validator::isValidDate(const char* date)
{
    if (StrLen(date) != 10) {
        return false;
    }
    if (date[2] != '-' || date[5] != '-') {
        return false;
    }
    char dd[3] = { date[0], date[1], '\0' };
    char mm[3] = { date[3], date[4], '\0' };
    char yyyy[5] = { date[6], date[7], date[8], date[9], '\0' };

    int day = StrToInt(dd);
    int month = StrToInt(mm);
    int year = StrToInt(yyyy);

    if (day < 1 || day > 31)   return false;
    if (month < 1 || month > 12) return false;
    if (year < 2025)             return false;

    return true;
}

bool Validator::isValidFee(const char* fee)
{
    float f = StrToFloat(fee);
    return f > 0;

}
//extra fucns for user help
int Validator::StrLen(const char* s)
{
    int i = 0;
    while (s[i] != '\0') {
        i++;
    }
    return i;
}


void Validator::StrCopy(char* dest, const char* src)
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}


bool Validator::StrEqual(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
            return false;
        i++;
    }
    return true;
}

void Validator::ToLower(char* dest, const char* src)
{
    int i = 0;
    while (src[i] != '\0')
    {
        if (src[i] >= 'A' && src[i] <= 'Z') {
            dest[i] = src[i] + 32;
        }
        else{
            dest[i] = src[i];
        }
        i++;
    }
    dest[i] = '\0';
}

bool Validator::StrEqualIgnoreCase(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        char ca, cb;
        if (a[i] >= 'A' && a[i] <= 'Z'){
            ca = a[i] + 32;
        }
        else {
            ca = a[i];
        }
        if (b[i] >= 'A' && b[i] <= 'Z') {
            cb = b[i] + 32;
        }
        else {
            cb = b[i];
        }
        if (ca != cb) {
            return false;
        }
        i++;
    }
    return true;
}

int Validator::StrToInt(const char* s)
{
    int result = 0;
    int i = 0;
    bool negative = false;
    if (s[0] == '-')
    {
        negative = true;
        i = 1;
    }
    while (s[i] != '\0')
    {
        result = result * 10 + (s[i] - '0');
        i++;
    }
    if (negative)
        return -result;
    else
        return result;
}

float Validator::StrToFloat(const char* s)
{
    float result = 0;
    int i = 0;
    bool afterDot = false;
    float divisor = 10.0f;

    while (s[i] != '\0')
    {
        if (s[i] == '.')
        {
            afterDot = true;
        }
        else
        {
            if (!afterDot)
                result = result * 10 + (s[i] - '0');
            else
            {
                result = result + (s[i] - '0') / divisor;
                divisor *= 10;
            }
        }
        i++;
    }
    return result;
}

void Validator::IntToStr(int num, char* dest)
{
    if (num == 0)
    {
        dest[0] = '0';
        dest[1] = '\0';
        return;
    }
    char temp[20];
    int i = 0;
    while (num > 0)
    {
        temp[i++] = '0' + (num % 10);
        num /= 10;
    }
    int j = 0;
    for (int k = i - 1; k >= 0; k--)
        dest[j++] = temp[k];
    dest[j] = '\0';
}

