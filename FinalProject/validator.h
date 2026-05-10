#ifndef VALIDATOR_H
#define VALIDATOR_H

class Validator
{
public:
    //statics because they dont belong to any single object but to the class combined.
    static bool isValidId(int id);
    static bool isValidDate(const char* date);
    static bool isValidTime(const char* slot);
    static bool isValidContact(const char* contact);
    static bool isValidPass(const char* password);
    static bool isPositiveNum(float num);
    static bool isValidFee(const char* fee);
    
    //extra fucns
    static int StrLen(const char* s);
    static void StrCopy(char* dest, const char* src);
    static bool StrEqual(const char* a, const char* b);
    static bool StrEqualIgnoreCase(const char* a, const char* b);
    static void ToLower(char* dest, const char* src);
    static int StrToInt(const char* s);
    static float StrToFloat(const char* s);
    static void IntToStr(int num, char* dest);

};

#endif