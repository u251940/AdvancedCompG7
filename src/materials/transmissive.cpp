#include "transmissive.h"

#define _USE_MATH_DEFINES // Must be defined BEFORE including math.h
#include <iostream>
#include <math.h>

Transmissive::Transmissive()
{ }

Transmissive::Transmissive(double ut_arg) :
    ut(ut_arg) {
}


Vector3D Transmissive::getReflectance(const Vector3D& n, const Vector3D& wo,
    const Vector3D& wi) const { // Compute f_r(n, wi, wo)

    std::cout << "Warning! Calling \"Material::getIndexOfRefraction()\" for a non-transmissive material"
        << std::endl;

    return -1;

};

double Transmissive::getIndexOfRefraction() const
{
    return ut;
}


Vector3D Transmissive::getEmissiveRadiance() const
{
    return Vector3D(0.0);
}


Vector3D Transmissive::getDiffuseReflectance() const
{
    std::cout << "Warning! Calling \"Material::getIndexOfRefraction()\" for a non-transmissive material"
        << std::endl;

    return -1;
}