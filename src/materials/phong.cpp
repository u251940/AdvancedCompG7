#include "phong.h"
#include "../core/utils.h"

#define _USE_MATH_DEFINES // Must be defined BEFORE including math.h
#include <iostream>
#include <math.h>

Phong::Phong()
{ }

Phong::Phong(Vector3D Kd_, Vector3D Ks_, float alpha_):
rho_d(Kd_), Ks(Ks_), alpha(alpha_){}


Vector3D Phong::getReflectance(const Vector3D& n, const Vector3D& wo,
    const Vector3D& wi) const { // Compute f_r(n, wi, wo)

    Vector3D wr = 2 * dot(n, wi) * n - wi;

    Vector3D res = rho_d / M_PI + (alpha + 2) / (2 * M_PI) * Ks * pow(std::max(0.0, dot(wr, wo)), alpha);

    return res;

};

double Phong::getIndexOfRefraction() const
{
    std::cout << "Warning! Calling \"Material::getIndexOfRefraction()\" for a non-transmissive material"
              << std::endl;

    return -1;
}


Vector3D Phong::getEmissiveRadiance() const
{
    return Vector3D(0.0);
}


Vector3D Phong::getDiffuseReflectance() const
{
    return rho_d;
}

