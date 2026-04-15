#pragma once
#include <string>
#include <ostream>


class int128 {
private:
    u_int64_t lo;
    u_int64_t hi; 
public:
    int128();
    int128(int64_t number);
    int128(std::string_view number);
    std::string str();

    operator double() const;
    operator int64_t() const;

    int128 operator+ (const int128 & other);
    int128 operator+= (const int128 & other);

    int128 operator- (const int128 & other);
    int128 operator-= (const int128 & other);

    int128 operator* (const int128 & other);
    int128 operator*= (const int128 & other);

    int128 operator/ (const int128 & other);
    int128 operator/= (const int128 & other);

    int128 operator- ();

    bool operator== (const int128 & other);
    bool operator!= (const int128 & other);
};

std::ostream& operator<< (std::ostream & out, const int128 & val) const;