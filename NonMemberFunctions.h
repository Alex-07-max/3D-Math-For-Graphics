#pragma once
#include "Vector3.h"

/////////////////////////////////////////////////////////////////////////////
//
// Nonmember functions
//
/////////////////////////////////////////////////////////////////////////////
// Compute the magnitude of a vector
inline float vectorMag(const Vector3 &a) {
    return sqrt(a.x*a.x + a.y*a.y + a.z*a.z);
}
// Compute the cross product of two vectors
inline Vector3 crossProduct(const Vector3 &a, const Vector3 &b) {
    return Vector3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

inline Vector3 convertToVector3(const Vector4 &v) {
    return Vector3(v.x, v.y, v.z);
}

// Scalar on the left multiplication, for symmetry
inline Vector3 operator *(float k, const Vector3 &v) {
    return Vector3(k * v.x, k * v.y, k * v.z);
}

// Compute the distance between two points
inline float distance(const Vector3 &a, const Vector3 &b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}
/////////////////////////////////////////////////////////////////////////////
//
// Global variables

//
/////////////////////////////////////////////////////////////////////////////
// We provide a global zero vector constant
extern const Vector3 kZeroVector;

Vector3 NormalSpace(const Vector3& v, int width, int height)
{
    return Vector3(((v.x + 1.f )/ 2.f)  * width , ((-v.y + 1.f )/ 2.f)  * width, 0.0f);
}