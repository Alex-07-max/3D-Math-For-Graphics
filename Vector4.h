#pragma once
#include "Vector3.h"
#include <iostream>

class Vector4
{
public:
    float x, y, z, w;
    Vector4() {}
    Vector4(float nx, float ny, float nz, float nw) : x(nx), y(ny), z(nz), w(nw) {}
    Vector4 ConvertToV4(const Vector3& v, float nw)
    {
        return Vector4(v.x, v.y, v.z, nw);
    }
    void print() const {
        std::cout << "(" << x << ", " << y << ", " << z << ", " << w << ")\n";
    }

};