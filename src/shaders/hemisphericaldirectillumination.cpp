#include "hemisphericaldirectillumination.h"
#include "../core/hemisphericalsampler.h"
#include "../core/utils.h"

#include <math.h>


HemisphericalDirectShader::HemisphericalDirectShader(double ambient_, int spp_) {
    ambient = ambient_;
    spp = spp_;
}


Vector3D HemisphericalDirectShader::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lsList) const
{
    HemisphericalSampler hemispherical_sam;
    Intersection its;

    if (Utils::getClosestIntersection(r, objList, its)) {
        Vector3D estimation = Vector3D(0.0, 0.0, 0.0);
        Intersection its2;

        if (its.shape->getMaterial().isEmissive()) {
            return its.shape->getMaterial().getEmissiveRadiance();
        }

        for (int s = 0; s < spp; s++) {
            // Generate random vector
            Vector3D rand_dir = hemispherical_sam.getSample(its.normal);
            //Shoot ray in random direction
            Ray rand_ray = Ray(its.itsPoint, rand_dir, r.depth + 1);

            if (Utils::getClosestIntersection(rand_ray, objList, its2)) {
                Vector3D wo = (r.o - its.itsPoint).normalized();
                Vector3D mat_reflectance = its.shape->getMaterial().getReflectance(its.normal, wo, rand_ray.d);

                if (its2.shape->getMaterial().isEmissive()) {
                    estimation += (its2.shape->getMaterial().getEmissiveRadiance() * mat_reflectance * dot(rand_ray.d, its.normal)) / (1 / (2 * M_PI));
                }
            }       
        }

        Vector3D mat_diff = its.shape->getMaterial().getDiffuseReflectance();
        return (ambient * mat_diff) + (estimation / spp);
    }
}
