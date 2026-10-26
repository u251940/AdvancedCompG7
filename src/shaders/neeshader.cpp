#include "neeshader.h"
#include "../core/utils.h"
#include "../core/hemisphericalsampler.h"

#include <math.h>

NEEShader::NEEShader() :
    spp(30), ambient(0.0)
{
}

NEEShader::NEEShader(Vector3D bgColor_, double ambient, int max_depth_, int spp) :
    Shader(bgColor_), ambient(ambient), max_depth(max_depth_), spp(spp)
{
}

Vector3D NEEShader::computeRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {

    Intersection its;
    HemisphericalSampler hemispherical_sam;

    if (Utils::getClosestIntersection(r, objList, its)) {

        Vector3D Lo = its.shape->getMaterial().getEmissiveRadiance();
        Vector3D rand_dir = hemispherical_sam.getSample(its.normal);
        double pdf = 1 / (2 * M_PI);

        if (r.depth < max_depth) {

            Ray nr = Ray(its.itsPoint, rand_dir, r.depth + 1, 0.0001, INFINITY);
            Lo += computeRadiance(nr, objList, lslist) * its.shape->getMaterial().getReflectance(its.normal, -r.d, rand_dir) * dot(rand_dir, its.normal) / pdf;
        }

        return Lo;

    }

    return bgColor;
}


Vector3D NEEShader::ReflectedRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {
    Vector3D Ldir = DirectRadiance();
    Vector3D Lind = IndirectRadiance();
    return Ldir + Lind;
}

Vector3D NEEShader::DirectRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {
    HemisphericalSampler random_sampler;
    Intersection its;

    if (Utils::getClosestIntersection(r, objList, its)) {
        random_sampler.getSample(its.normal);
    }
    
}

Vector3D NEEShader::IndirectRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {
    ;
}

Vector3D NEEShader::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {

    Vector3D Lo = Vector3D(0.0);
    Intersection its;

    if (Utils::getClosestIntersection(r, objList, its)) {

        for (int i = 0; i < spp; i++) {
            Lo += computeRadiance(r, objList, lslist);
        }

        return Lo / spp;
    }

    return bgColor;
}