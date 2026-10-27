#include "neeshader.h"
#include "../core/utils.h"
#include "../core/hemisphericalsampler.h"

#include <math.h>

NEEShader::NEEShader() :
    spp(30), ambient(0.0), max_depth(5), Shader(0.0)
{
}

NEEShader::NEEShader(Vector3D bgColor_, double ambient, int max_depth_, int spp) :
    Shader(bgColor_), ambient(ambient), max_depth(max_depth_), spp(spp)
{
}

Vector3D NEEShader::computeRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {

    Intersection its;
    HemisphericalSampler hemispherical_sam;
    Vector3D Le = Vector3D(0.0);
    Vector3D Lr;

    if (Utils::getClosestIntersection(r, objList, its)) {
        if (its.shape->getMaterial().isEmissive()) {
            Le = its.shape->getMaterial().getEmissiveRadiance();
        }
        
        Lr = ReflectedRadiance(r, objList, lslist);
        
    }
    return Le + Lr;
    //return bgColor;
}


Vector3D NEEShader::ReflectedRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {
    Vector3D Ldir = DirectRadiance(r, objList, lslist);
    Vector3D Lind = IndirectRadiance(r, objList, lslist);
    return Ldir + Lind;
}

Vector3D NEEShader::DirectRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {
    Intersection its;
    Vector3D L_dir = Vector3D(0.0);

    if (Utils::getClosestIntersection(r, objList, its)) {

        for (int i = 0; i < lslist.size(); i++) {
            // Constants
            Vector3D nx = its.normal;
            double pA = 1 / (lslist.at(i)->getArea());
            Vector3D ny = lslist.at(i)->getNormal();

            for (int j = 0; j < spp; j++) {
                // Constants
                Vector3D y = lslist.at(i)->sampleLightPosition();
                Vector3D wi = (y - its.itsPoint).normalized();
                Ray sha(its.itsPoint, wi, r.depth + 1, 0.0001, (y - its.itsPoint).length());
                Intersection sha_i;

                if (Utils::getClosestIntersection(sha, objList, sha_i) == 0) { //Same as visibility term

                    float G = (std::fmax(0.0, dot(nx, wi)) * std::fmax(0.0, dot(-wi, ny))) / (y - its.itsPoint).lengthSq();
                    L_dir += (lslist.at(i)->getIntensity() * its.shape->getMaterial().getReflectance(nx, -r.d, wi) * G) / pA;

                }

            }
        }

        L_dir = L_dir / spp + its.shape->getMaterial().getDiffuseReflectance() * ambient;

        return L_dir;
    }

    return L_dir;
}

Vector3D NEEShader::IndirectRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {

    Vector3D Lind = Vector3D(0.0);
    Intersection its;
    HemisphericalSampler hemispherical_sam;

    if (Utils::getClosestIntersection(r, objList, its)) {
        Vector3D rand_dir = hemispherical_sam.getSample(its.itsPoint);
        Ray rand_ray = Ray(its.itsPoint, rand_dir, r.depth + 1);
        Intersection its2;

        if (rand_ray.depth < max_depth) {
            if (Utils::getClosestIntersection(rand_ray, objList, its2)) {
                Vector3D wo = (r.o - its.itsPoint).normalized();
                Lind = ReflectedRadiance(rand_ray, objList, lslist) * (its2.shape->getMaterial().getReflectance(its2.normal, wo, rand_ray.d)* std::fmax(0.0, dot(rand_dir, its.normal))) / (1 / (2 * M_PI));
            }
        }
        return Lind;
    }
}

Vector3D NEEShader::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const   
{
    return computeRadiance(r, objList, lslist);
}