#pragma once
#include <cmath>

/////////////////////////////////////////////////////////////////////////////
//
// class Vector3 — a simple 3D vector class
//
/////////////////////////////////////////////////////////////////////////////

class Vector3
{
public:
    float x, y, z;
    //Constructors
    //Copy constructor
    Vector3(const Vector3 &a) : x(a.x), y(a.y), z(a.z) {}
    //Constructor given x, y, z
    Vector3(float nx = 0, float ny = 0, float nz = 0) : x(nx), y(ny), z(nz) {}
    // Standard object maintenance
    // Assignment. We adhere to C convention and
    // return reference to the lvalue
    Vector3 &operator =(const Vector3 &a)
    {
        x = a.x; y = a.y; z = a.z; return *this;
    }
    //Check for equality
    bool operator ==(const Vector3 &a) const
    {
        return (x == a.x && y == a.y && z == a.z);
    }
    //Check for inequality
    bool operator !=(const Vector3 &a) const
    {
        return x!=a.x || y!=a.y || z!=a.z;
    }
    // Vector operations
    // Set the vector to zer0
    void zero()
    {
        x = y = z = 0.0f;
    }
    // Unary minus returns the negative of the vector
    Vector3 operator -() const
    {
        return Vector3(-x, -y, -z);
    }
    // Addition and subtraction
    Vector3 operator +(const Vector3 &a) const
    {
        return Vector3(x + a.x, y + a.y, z + a.z);
    }
    Vector3 operator -(const Vector3 &a) const
    {
        return Vector3(x - a.x, y - a.y, z - a.z);
    }

    // Multiplication and division by scalar
    Vector3 operator *(float f) const
    {
            return Vector3(x * f, y * f, z * f);
    }

    Vector3 operator /(float f) const
    {
        float inv = 1.0f / f;
        return Vector3(x * inv, y * inv, z * inv);
    }

    //Combined assignment operators to conform to
    //C notation convention

    Vector3 &operator +=(const Vector3 &a)
    {
        x += a.x; y += a.y; z += a.z;
        return *this;
    }
    Vector3 &operator -=(const Vector3 &a)
    {
        x -= a.x; y -= a.y; z -= a.z;
        return *this;
    }
    Vector3 &operator *=(float f)
    {
        x *= f; y *= f; z *= f;
        return *this;
    }
    Vector3 &operator /=(float f)
    {
        float inv = 1.0f / f;
        x *= inv; y *= inv; z *= inv;
        return *this;
    }
    //Normalize the vector
    void normalize()
    {
        float length = std::sqrt(x * x + y * y + z * z);
        if (length != 0.0f)
        {
            float invLength = 1.0f / length;
            x *= invLength;
            y *= invLength;
            z *= invLength;
        }
    }
    // Vector dot product, we overload the * operator
    float operator *(const Vector3 &a) const
    {
        return x * a.x + y * a.y + z * a.z;
    }

};



