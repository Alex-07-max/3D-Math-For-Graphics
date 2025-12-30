#pragma once
#include <cmath>
#include "Vector4.h"
#include <iostream>
#include "NonMemberFunctions.h"

class Mat4
{
public:
    float m[4][4];
    Mat4()
    {
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 4; ++j)
                m[i][j] = (i == j) ? 1.0f : 0.0f; // Identity matrix
    }

    Vector4 operator*(const Vector4& v) const
    {
        Vector4 result;
        result.x = m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3] * v.w;
        result.y = m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3] * v.w;
        result.z = m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3] * v.w;
        result.w = m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3] * v.w;
        return result;
    }

    //Translation matrix
    static Mat4 translate(float tx, float ty, float tz)
    {
        Mat4 T;
        T.m[0][3] = tx;
        T.m[1][3] = ty;
        T.m[2][3] = tz;
        return T;
    }

    // Scaling matrix
    static Mat4 scale(float sx, float sy, float sz)
    {
        Mat4 S;
        S.m[0][0] = sx;
        S.m[1][1] = sy;
        S.m[2][2] = sz;
        return S;
    }

    // Rotation matrix around the Z-axis
    static Mat4 rotateZ(float theta)
    {
        Mat4 R;
        R.m[0][0] = cos(theta);  R.m[0][1] = -sin(theta);
        R.m[1][0] = sin(theta);  R.m[1][1] = cos(theta);
        return R;
    }


    static Mat4 rotateY(float theta)
    {
        Mat4 R;
        R.m[0][0] = cos(theta);  R.m[0][2] = sin(theta);
        R.m[2][0] = -sin(theta); R.m[2][2] = cos(theta);
        return R;
    }

    static Mat4 rotateX(float theta)
    {
        Mat4 R;
        R.m[1][1] = cos(theta);  R.m[1][2] = -sin(theta);
        R.m[2][1] = sin(theta);  R.m[2][2] = cos(theta);
        return R;
    }

    static Mat4 view(float cx, float cy, float cz)
    {
        Mat4 T = Mat4::translate(-cx, -cy, -cz);
        // Mat4 Rx = Mat4::rotateX(-pitch);
        // Mat4 Ry = Mat4::rotateY(-yaw);
        // Mat4 Rz = Mat4::rotateZ(-roll);
        // return Rz * Ry * Rx * T;
        return T;
    }

    // Matrix multiplication
    Mat4 operator*(const Mat4& other) const {
        Mat4 result;

        for (int i = 0; i < 4; ++i) {        // row of this
            for (int j = 0; j < 4; ++j) {    // column of other
                result.m[i][j] = 0.0f;
                for (int k = 0; k < 4; ++k) { // sum over row×column
                    result.m[i][j] += m[i][k] * other.m[k][j];
                }
            }
        }

        return result;
    }

    static Mat4 perspective(float fovY, float aspect, float near, float far)
    {
        Mat4 P;

        float t = tan(fovY * 0.5f);

        P.m[0][0] = 1.0f / (aspect * t);
        P.m[1][1] = 1.0f / t;
        P.m[2][2] = (far + near) / (near - far);
        P.m[2][3] = (2.0f * far * near) / (near - far);
        P.m[3][2] = -1.0f;
        P.m[3][3] = 0.0f;

        return P;
    }

    static Mat4 lookAt(const Vector3& pos, const Vector3& forward, const Vector3& up)
    {
        Vector3 f = forward;
        f.normalize();

        Vector3 r = crossProduct(f, up);
        r.normalize();

        Vector3 u = crossProduct(r, f);

        Mat4 V;

        V.m[0][0] = r.x;  V.m[0][1] = r.y;  V.m[0][2] = r.z;
        V.m[1][0] = u.x;  V.m[1][1] = u.y;  V.m[1][2] = u.z;
        V.m[2][0] = -f.x; V.m[2][1] = -f.y; V.m[2][2] = -f.z;

        V.m[0][3] = -(r * pos);
        V.m[1][3] = -(u * pos);
        V.m[2][3] =  (f * pos);

        return V;

    }

    // Print the matrix (for debugging)
    void print() const {
        for (int i = 0; i < 4; ++i){
            for (int j = 0; j < 4; ++j){
                std::cout << m[i][j] << " ";
            }
            std::cout << "\n";
        }
    }

};