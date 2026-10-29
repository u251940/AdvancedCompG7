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
    }

     Lr = ReflectedRadiance(r, objList, lslist);

    return Le + Lr;
    //return bgColor;
}


Vector3D NEEShader::ReflectedRadiance(const Ray& r, const std::vector<Shape*>& objList, const std::vector<LightSource*>& lslist) const {
    Intersection its;
    
    if (Utils::getClosestIntersection(r, objList, its)) {
        if (r.depth >= max_depth) {
            if (its.shape->getMaterial().isEmissive()) {
                return its.shape->getMaterial().getEmissiveRadiance();
            }
            else {
                return Vector3D(0.0);
            }
        }
    }

    //NOISE CAUSED DUE TO SHARP SPECULAR
    // We need some other methods like important sampling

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

            // Constants
            Vector3D y = lslist.at(i)->sampleLightPosition();
            Vector3D wi = (y - its.itsPoint).normalized();
            Ray sha(its.itsPoint, wi, r.depth + 1, 0.0001, (y - its.itsPoint).length());
            Intersection sha_i;

            if (Utils::hasIntersection(sha, objList) == 0) { //Same as visibility term
                //MIRROR


                    float G = (std::fmax(0.0, dot(nx, wi)) * std::fmax(0.0, dot(-wi, ny))) / (y - its.itsPoint).lengthSq();
                    L_dir += (lslist.at(i)->getIntensity() * its.shape->getMaterial().getReflectance(nx, -r.d, wi) * G) / pA;
                    //ambient_vec = its.shape->getMaterial().getDiffuseReflectance() * ambient;
                }

        }

        L_dir = L_dir; //NO AMBIENT VEC IF THERE'S INDIRECT LIGHTNING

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

        //CHECK THIS, TRY THE PREVIOUS WAY


        //Once light is sampled by direct, just treat is as diffuse
        //If not, the light will get sampled by both the direct and indirect light
        //if (its.shape->getMaterial().isEmissive()) { //Handle emission since call below only calls reflected radiance and emission gets omitted
        //    return its.shape->getMaterial().getEmissiveRadiance(); //add it as if it were phong (call the reflectedradiance(), ...)
        //}

        Vector3D rand_dir = hemispherical_sam.getSample(its.normal);
        double pdf = 1 / (2 * M_PI);
        Ray nr = Ray(its.itsPoint, rand_dir, r.depth + 1, 0.0001, INFINITY);

        Lind += (ReflectedRadiance(nr, objList, lslist) * its.shape->getMaterial().getReflectance(its.normal, -r.d, nr.d) * std::fmax(0.0, dot(rand_dir, its.normal))) / pdf;
        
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