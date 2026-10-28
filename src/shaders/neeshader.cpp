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
    Vector3D Le = Vector3D(0.0);
    Vector3D Lr = Vector3D(0.0);

    if (Utils::getClosestIntersection(r, objList, its)) {
        if (its.shape->getMaterial().isEmissive()) {
            Le = its.shape->getMaterial().getEmissiveRadiance();
        }
        else {
            Lr = ReflectedRadiance(r, objList, lslist);
        }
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
    Vector3D ambient_vec;

    if (Utils::getClosestIntersection(r, objList, its)) {
        for (int i = 0; i < lslist.size(); i++) {
            // Constants
            Vector3D nx = its.normal;
            double pA = 1 / (lslist.at(i)->getArea());
            Vector3D ny = lslist.at(i)->getNormal();

            // Constants
            Vector3D y = lslist.at(i)->sampleLightPosition();
            Vector3D wi = (y - its.itsPoint).normalized();
            Ray sha(its.itsPoint, wi, r.depth + 1, 0.0001, (y - its.itsPoint).length());
            Intersection sha_i;

            if (Utils::getClosestIntersection(sha, objList, sha_i) == 0) { //Same as visibility term
                //MIRROR
                if (its.shape->getMaterial().hasSpecular() == true) {
                    Vector3D wr = 2 * dot(-r.d, its.normal) * its.normal + r.d;
                    Ray nr = Ray(its.itsPoint, wr, r.depth + 1, 0.0001, INFINITY); //Create ray with mirrored direction
                    return ReflectedRadiance(nr, objList, lslist);
                }

                //TRANSMISSION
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
                        return ReflectedRadiance(nr, objList, lslist);
                    }

                    else { // Transmission occurs, get wt
                        Vector3D wt = -ut * wo + n * (ut * dot(n, wo) - sqrt(rad));
                        Ray nr = Ray(its.itsPoint, wt, r.depth + 1, 0.0001, INFINITY); //+1 as it is the second bounce of the original ray r
                        return ReflectedRadiance(nr, objList, lslist);
                    }
                }


                else {
                    float G = (std::fmax(0.0, dot(nx, wi)) * std::fmax(0.0, dot(-wi, ny))) / (y - its.itsPoint).lengthSq();
                    L_dir += (lslist.at(i)->getIntensity() * its.shape->getMaterial().getReflectance(nx, -r.d, wi) * G) / pA;
                    ambient_vec = its.shape->getMaterial().getDiffuseReflectance() * ambient;
                }

            }
        }

        L_dir = L_dir + ambient_vec;

        return L_dir;
    }

    return L_dir;
}

Vector3D NEEShader::IndirectRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {

    Vector3D Lind = Vector3D(0.0);
    Intersection its;
    HemisphericalSampler hemispherical_sam;

    if (Utils::getClosestIntersection(r, objList, its)) {
        //Return early if more than max depth
        if (r.depth >= max_depth) {
            return Vector3D(0.0);
        }

        if (its.shape->getMaterial().isEmissive()) { //Handle emission since call below only calls reflected radiance and emission gets omitted
            return its.shape->getMaterial().getEmissiveRadiance();
        }

        //MIRROR
        if (its.shape->getMaterial().hasSpecular() == true) {
            Vector3D wr = 2 * dot(-r.d, its.normal) * its.normal + r.d;
            Ray nr = Ray(its.itsPoint, wr, r.depth + 1, 0.0001, INFINITY); //Create ray with mirrored direction
            return ReflectedRadiance(nr, objList, lslist);
        }

        //TRANSMISSION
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
                return ReflectedRadiance(nr, objList, lslist);
            }

            else { // Transmission occurs, get wt
                Vector3D wt = -ut * wo + n * (ut * dot(n, wo) - sqrt(rad));
                Ray nr = Ray(its.itsPoint, wt, r.depth + 1, 0.0001, INFINITY); //+1 as it is the second bounce of the original ray r
                return ReflectedRadiance(nr, objList, lslist);
            }
        }

        else {

            Vector3D rand_dir = hemispherical_sam.getSample(its.normal);
            double pdf = 1 / (2 * M_PI);
            Ray nr = Ray(its.itsPoint, rand_dir, r.depth + 1, 0.0001, INFINITY);

            Lind += (ReflectedRadiance(nr, objList, lslist) * its.shape->getMaterial().getReflectance(its.normal, -r.d, nr.d) * std::fmax(0.0, dot(rand_dir, its.normal))) / pdf;
        }
    }
    return Lind;
}

Vector3D NEEShader::computeColor(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const   
{
    Vector3D Lo = Vector3D(0.0);
    for (int s = 0; s < spp; s++) { //Iterating over spp here because if we did it inside direct or indirect radiance we would have many spp's over spp.
        // With this approach, we still take spp paths instead of recursive spp, making the operations cheaper
        Lo += computeRadiance(r, objList, lslist);
    }

    return Lo/spp;
}