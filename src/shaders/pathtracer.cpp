#include "pathtracer.h"
#include "../core/utils.h"
#include "../core/hemisphericalsampler.h"

#include <math.h>

PathTracer::PathTracer() :
    spp(30), ambient(0.0), max_depth(5)
{
}

PathTracer::PathTracer(Vector3D bgColor_, double ambient, int max_depth_, int spp) :
    Shader(bgColor_), ambient(ambient), max_depth(max_depth_), spp(spp)
{
}

Vector3D PathTracer::computeRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {

    Vector3D Lo = Vector3D(0.0);
    Intersection its;
    HemisphericalSampler hemispherical_sam;

    if (Utils::getClosestIntersection(r, objList, its)) {

        if (its.shape->getMaterial().hasSpecular() == 0) {
            return its.shape->getMaterial().getEmissiveRadiance();
        }

        Vector3D rand_dir = hemispherical_sam.getSample(its.normal);
        double pdf = 1 / (2 * M_PI);

        if (r.depth < max_depth) {

            if (its.shape->getMaterial().hasSpecular()) {

                Vector3D wr = 2 * dot(-r.d, its.normal) * its.normal + r.d;
                Ray nr = Ray(its.itsPoint, wr, r.depth + 1, 0.0001, INFINITY); //Create ray with mirrored direction
                return computeRadiance(nr, objList, lslist);

            }

            else if (its.shape->getMaterial().hasTransmission()) {

                // Compute transmittive refraction by components
                double ut = its.shape->getMaterial().getIndexOfRefraction();
                Vector3D n = its.normal;
                Vector3D wo = -r.d;

                if (dot(wo, n) < 0.0) {//Less than 90�, ray is entering the sphere 
                    // Invert ratio
                    ut = 1.0 / ut;
                    n = -n; // Invert so that computations line up as if it were coming from the outside of the sphere
                }

                double rad = 1 - pow(ut, 2) * (1 - pow(dot(n, wo), 2));

                // Check if reflection happens from the inside or the outside 

                if (rad < 0) { // Total internal reflection, no tranmission occurs, just return specular color
                    Vector3D wr = 2 * dot(wo, n) * n - wo;
                    Ray nr = Ray(its.itsPoint, wr, r.depth + 1, 0.0001, INFINITY); //Create ray with mirrored direction
                    return computeRadiance(nr, objList, lslist);
                }

                else { // Transmission occurs, get wt
                    Vector3D wt = -ut * wo + n * (ut * dot(n, wo) - sqrt(rad));
                    Ray nr = Ray(its.itsPoint, wt, r.depth + 1, 0.0001, INFINITY); //+1 as it is the second bounce of the original ray r
                    return computeRadiance(nr, objList, lslist);
                }
            }

            else {

                Ray nr = Ray(its.itsPoint, rand_dir, r.depth + 1, 0.0001, INFINITY);
                Lo += computeRadiance(nr, objList, lslist) * its.shape->getMaterial().getReflectance(its.normal, -r.d, rand_dir) * std::fmax(0.0, dot(rand_dir, its.normal)) / pdf;

            }


        }

        return Lo;

    }

    return bgColor;
}

Vector3D PathTracer::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {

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