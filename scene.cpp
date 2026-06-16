#include <GL/glut.h>      
#include <math.h>          
#include <string.h>        
#include "scene.h"         
#include "animation.h"     

#define PI 3.14159265f     


float sun_self_rot   = 0.0f;  // sun spin angle
int   focused_planet = -1;    // which planet clicked (-1 = none)
float focus_scale    = 1.0f;  // zoom scale for focused planet
int   show_all_moons = 0;     // show moons always
int   solo_render    = 0;     // drawing right-panel only
static int   show_labels = 1; // show planet name labels
float        asteroid_angles[280]; // each asteroid's orbit angle
static float asteroid_radii[280];  // each asteroid's orbit radius
static float asteroid_speeds[280]; // each asteroid's orbit speed


// Fields: name, orbit_a, orbit_b, planet_r, orbit_speed,
//         self_speed, angle, self_rot, r, g, b,
//         has_rings, ring_inner, ring_outer, ring_tilt,
//         moons[], moon_count, axial_tilt, distance_au
Planet planets[NUM_PLANETS] = {
  // Mercury — small, grey, no moons
  { "Mercury", 2.2f, 2.10f, 0.09f, 47.9f, 10.0f, 0.0f,0.0f, 0.70f,0.60f,0.50f, 0,0,0,0,
    {}, 0, 0.03f, 0.39f },

  // Venus — yellowish, slow spin, no moons
  { "Venus",   3.0f, 2.98f, 0.17f, 35.0f,  4.0f, 1.2f,0.0f, 0.90f,0.75f,0.30f, 0,0,0,0,
    {}, 0, 177.4f, 0.72f },

  // Earth — blue, 1 moon, 23.5 degree tilt
  { "Earth",   4.0f, 3.98f, 0.18f, 29.8f, 15.0f, 2.5f,0.0f, 0.20f,0.50f,0.90f, 0,0,0,0,
    {{ "Moon", 0.38f, 0.06f, 36.0f, 0.0f, 0.80f,0.78f,0.72f }}, 1,
    23.5f, 1.00f },

  // Mars — red, 2 moons (Phobos + Deimos)
  { "Mars",    5.2f, 5.07f, 0.11f, 24.1f, 14.6f, 0.8f,0.0f, 0.80f,0.30f,0.20f, 0,0,0,0,
    {{ "Phobos", 0.22f,0.04f,55.0f,0.0f, 0.65f,0.55f,0.45f },
     { "Deimos", 0.32f,0.03f,28.0f,1.8f, 0.60f,0.55f,0.48f }}, 2,
    25.2f, 1.52f },

  // Jupiter — largest, 4 Galilean moons
  { "Jupiter", 7.5f, 7.32f, 0.55f, 13.1f, 36.0f, 3.5f,0.0f, 0.80f,0.65f,0.40f, 0,0,0,0,
    {{ "Io",      0.85f,0.07f,24.0f,0.0f, 0.90f,0.85f,0.20f },  // volcanic yellow
     { "Europa",  1.10f,0.06f,18.0f,1.4f, 0.80f,0.90f,0.95f },  // icy blue-white
     { "Ganymede",1.40f,0.09f,13.0f,2.8f, 0.70f,0.65f,0.55f },  // largest moon
     { "Callisto",1.75f,0.08f,9.0f, 4.2f, 0.50f,0.48f,0.45f }}, 4, // darkest moon
    3.1f, 5.20f },

  // Saturn — has rings (ring_inner=0.62, ring_outer=1.10), 1 moon Titan
  { "Saturn",  10.0f,9.54f, 0.45f,  9.7f, 22.0f, 1.0f,0.0f, 0.90f,0.82f,0.50f,
    1, 0.62f, 1.10f, 27.0f,  // has_rings=1, ring tilt=27 degrees
    {{ "Titan",   1.60f,0.09f, 8.0f,0.0f, 0.88f,0.60f,0.25f }}, 1,
    26.7f, 9.58f },

  // Uranus — sideways tilt 97deg, has rings, self_speed negative = retrograde spin
  { "Uranus",  13.5f,13.4f, 0.30f,  6.8f, -21.0f,2.2f,0.0f, 0.50f,0.80f,0.90f,
    1, 0.40f, 0.60f, 97.0f,  // axial tilt 97 = rolls on its side
    {}, 0, 97.8f, 19.2f },

  // Neptune — dark blue, 1 moon Triton (speed=-6 = retrograde orbit)
  { "Neptune", 17.0f,16.9f, 0.28f,  5.4f, 22.0f, 4.0f,0.0f, 0.20f,0.30f,0.85f, 0,0,0,0,
    {{ "Triton",  0.70f,0.06f,-6.0f,0.0f, 0.55f,0.75f,0.80f }}, 1, // negative speed = backwards orbit
    28.3f, 30.05f },
};

// hash2: two ints in → random float 0-1 out (no pattern)
static float hash2(int x, int y) {
    unsigned int h = (unsigned int)(x * 1664525 + y * 22695477 + 1013904223); // mix x,y
    h ^= (h >> 13);          // scramble bits
    h *= 0x5bd1e995u;        // multiply-hash
    h ^= (h >> 15);          // scramble again
    return (float)(h & 0xFFFF) / 65535.0f; // normalise to 0-1
}

// noise2: smooth random value at any (x,y) point
static float noise2(float x, float y) {
    int ix = (int)floorf(x);  // grid cell x
    int iy = (int)floorf(y);  // grid cell y
    float fx = x - ix;        // fractional x inside cell
    float fy = y - iy;        // fractional y inside cell

    // smoothstep: makes edges blend smoothly (3t²-2t³)
    float ux = fx*fx*(3.0f-2.0f*fx);
    float uy = fy*fy*(3.0f-2.0f*fy);

    // sample hash at 4 grid corners
    float a = hash2(ix,   iy);    // bottom-left
    float b = hash2(ix+1, iy);    // bottom-right
    float c = hash2(ix,   iy+1);  // top-left
    float d = hash2(ix+1, iy+1);  // top-right
    return a*(1-ux)*(1-uy) + b*ux*(1-uy) + c*(1-ux)*uy + d*ux*uy;
}

static float fnoise(float x, float y) {
    return noise2(x,y)*0.5f              // coarse detail
         + noise2(x*2.1f, y*2.1f)*0.3f  // medium detail
         + noise2(x*4.3f, y*4.3f)*0.2f; // fine detail
}

// idx = planet index (0=Mercury, 7=Neptune)
// lat = latitude in radians (-PI/2 to PI/2)
// lon = longitude in radians (0 to 2*PI)
// self_rot_rad = current rotation angle
static void planet_color(int idx, float lat, float lon, float self_rot_rad) {
    // map lon+rotation and lat into noise coordinates
    float nx = (lon + self_rot_rad) * (3.0f / (2.0f*PI)); // longitude → noise x
    float ny = (lat + PI*0.5f)      * (3.0f / PI);        // latitude → noise y

    float n  = fnoise(nx, ny);              // main noise value
    float n2 = fnoise(nx*1.7f+7.3f, ny*1.7f+2.1f); // secondary noise (offset so different pattern)

    float r, g, b; 

    switch (idx) {

    // ---- MERCURY (case 0) ----
    case 0: {
        float base = 0.42f + n*0.22f;       // grey base, noise adds brightness variation
        float warm = 0.06f * (1.0f - fabsf(lat)/(PI*0.5f)); // equator slightly warmer
        r = base + warm*0.15f;  // slight red-warm tint at equator
        g = base - 0.02f;       // slightly less green
        b = base - 0.07f;       // least blue = warm grey

        float crater = (n < 0.28f) ? 0.75f : 1.0f; // dark patches = craters 
        r *= crater; g *= crater; b *= crater;       // darken crater areas
    } break;

    // ---- VENUS (case 1) ----
    case 1: {
        float band = sinf(lat * 5.0f + n*1.5f);       // horizontal cloud bands
        float cloud = 0.78f + band*0.08f + n2*0.06f;  // cloud brightness
        r = cloud * 0.96f;  // near-white yellowish
        g = cloud * 0.84f;  // less green
        b = cloud * 0.28f;  // very little blue = yellow look

        float pf = expf(-lat*lat*8.0f); // bright equatorial band (Gaussian peak at equator)
        r += pf*0.06f; g += pf*0.05f; b += pf*0.02f; // slight equator brightening
    } break;

    // ---- EARTH (case 2) ----
    case 2: {
        float abs_lat = fabsf(lat); // distance from equator (same for north/south)

        if (abs_lat > 1.15f) {
            // polar ice caps — bright white-blue
            r = 0.88f + n*0.10f; g = 0.90f + n*0.08f; b = 0.96f + n*0.04f;
        } else if (abs_lat > 0.95f) {
            // ice-to-ocean transition zone — blend ice and sea colour
            float t = (abs_lat - 0.95f) / 0.20f; // t=0 at ocean edge, t=1 at full ice
            float ice_r=0.88f, ice_g=0.90f, ice_b=0.96f; // ice colour
            float sea_r=0.08f, sea_g=0.25f, sea_b=0.65f; // ocean colour
            r = ice_r*t + sea_r*(1-t); // lerp: mix ice and ocean
            g = ice_g*t + sea_g*(1-t);
            b = ice_b*t + sea_b*(1-t);
        } else {
            // main surface — ocean or land decided by noise
            float land_thresh = 0.48f + sinf(lat*2.3f)*0.05f; // slightly wavy coastline
            if (n > land_thresh) {
                // LAND — colour depends on latitude (temperature)
                float temp = cosf(lat*2.0f); // +1 at equator, -1 at poles
                if (temp > 0.6f) {
                    // tropical — lush green
                    r = 0.14f + n2*0.12f;
                    g = 0.42f + n2*0.18f; // high green
                    b = 0.08f + n2*0.05f;
                } else if (temp > 0.0f) {
                    // temperate — duller green/brown
                    r = 0.20f + n2*0.18f;
                    g = 0.38f + n2*0.15f;
                    b = 0.10f + n2*0.06f;
                } else {
                    // tundra — grey-green
                    r = 0.30f + n2*0.12f;
                    g = 0.32f + n2*0.10f;
                    b = 0.20f + n2*0.08f;
                }
                if (n > 0.72f) { float s=0.3f; r+=s; g+=s; b+=s; } // mountain snow peaks
                if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f; if (b>1.0f) b=1.0f; // clamp 0-1
            } else {
                // OCEAN — deeper = darker blue
                float depth = n / land_thresh;   // 0=shallow, 1=deep
                r = 0.06f + depth*0.04f;         // very little red
                g = 0.18f + depth*0.12f + n2*0.08f; // some green (shallow water)
                b = 0.55f + depth*0.25f + n2*0.10f; // lots of blue
                if (b>1.0f) b=1.0f;
            }
        }
        // cloud wisps overlay — thin bright streaks
        float cloud = n2 * 0.18f * sinf(lat*4.0f + n*2.0f);
        if (cloud > 0.0f) { r+=cloud; g+=cloud; b+=cloud; } // add white to simulate cloud
        if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f; if (b>1.0f) b=1.0f;
    } break;

    // ---- MARS (case 3) ----
    case 3: {
        float abs_lat = fabsf(lat);
        if (abs_lat > 1.25f) {
            // polar ice caps — slightly pinkish-white (CO2 ice)
            r = 0.88f + n*0.08f; g = 0.80f + n*0.08f; b = 0.76f + n*0.10f;
        } else {
            float dust = n*0.35f + n2*0.15f;    // dust storm variation
            r = 0.68f + dust*0.25f;              // strong red
            g = 0.22f + dust*0.12f;              // little green
            b = 0.10f + dust*0.05f;              // very little blue
            if (n < 0.30f) { float s=0.65f; r*=s; g*=s; b*=s; } // dark basalt rocks
            if (n2 < 0.22f && abs_lat < 0.5f) { r*=0.70f; g*=0.68f; b*=0.68f; } // dark valleys
            if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f; if (b>1.0f) b=1.0f;
        }
    } break;

    // ---- JUPITER (case 4) ----
    case 4: {
        float band_lat = lat * (180.0f/PI); // convert lat to degrees for band calculation
        float band  = sinf(band_lat * 0.30f + n*0.8f);  // main wide bands
        float band2 = sinf(band_lat * 0.80f + n2*1.2f); // narrower sub-bands
        float swirl = n*0.4f + n2*0.3f;                 // turbulent swirl amount

        if (band > 0.3f) {
            // light zone — cream/white
            r = 0.88f + swirl*0.08f;
            g = 0.78f + swirl*0.06f;
            b = 0.52f + swirl*0.08f;
        } else if (band > -0.2f) {
            // belt — brown-orange
            r = 0.72f + swirl*0.12f;
            g = 0.44f + swirl*0.10f;
            b = 0.22f + swirl*0.05f;
        } else {
            // dark belt
            r = 0.55f + swirl*0.15f;
            g = 0.32f + swirl*0.08f;
            b = 0.18f + swirl*0.04f;
        }
        float sb = band2 * 0.10f;             // sub-band brightness shift
        r += sb; g += sb*0.6f; b -= sb*0.3f; // sub-band tint adjustment

        // GREAT RED SPOT — oval storm at lat=-0.35, lon=1.0
        float spot_lat = lat - (-0.35f); // distance from spot centre latitude
        float spot_lon = lon - 1.0f;     // distance from spot centre longitude
        while (spot_lon >  PI) spot_lon -= 2.0f*PI; // wrap longitude
        while (spot_lon < -PI) spot_lon += 2.0f*PI;
        float spot_dist = sqrtf(spot_lat*spot_lat*6.0f + spot_lon*spot_lon*1.5f); // oval distance
        if (spot_dist < 0.45f) {            // inside spot radius
            float t = 1.0f - spot_dist/0.45f; // 1 at centre, 0 at edge
            t = t*t;                           // smooth falloff
            r = r*(1-t) + 0.82f*t; // blend to red-orange
            g = g*(1-t) + 0.20f*t;
            b = b*(1-t) + 0.10f*t;
        }
        if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f; if (b>1.0f) b=1.0f;
    } break;

    // ---- SATURN (case 5) ----
    case 5: {
        float band_lat = lat * (180.0f/PI); // lat in degrees
        float band  = sinf(band_lat * 0.25f + n*0.5f); // wider/softer bands than Jupiter
        float swirl = n*0.3f + n2*0.2f;                // less turbulent than Jupiter
        if (band > 0.1f) {
            r = 0.92f + swirl*0.06f; // pale cream zones
            g = 0.84f + swirl*0.06f;
            b = 0.54f + swirl*0.08f;
        } else {
            r = 0.78f + swirl*0.10f; // warm tan belts
            g = 0.66f + swirl*0.08f;
            b = 0.36f + swirl*0.06f;
        }
        float pole = expf(-lat*lat*2.5f) * 0.0f; // (unused — placeholder for polar effect)
        float abs_lat = fabsf(lat);
        if (abs_lat > 1.30f) { r*=0.75f; g*=0.72f; b*=0.68f; } // polar darkening
        if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f; if (b>1.0f) b=1.0f;
        (void)pole; // suppress unused variable warning
    } break;

    // ---- URANUS (case 6) ----
    case 6: {
        float band = sinf(lat * 3.0f + n*0.4f) * 0.06f; // very subtle banding
        r = 0.42f + n*0.06f + band*0.3f; // low red = blue-green
        g = 0.78f + n*0.05f + band*0.4f; // high green
        b = 0.86f + n*0.04f + band*0.2f; // high blue → cyan-teal colour
        float pf = expf(-lat*lat*1.5f) * 0.08f; // equatorial blue brightening
        b += pf; g += pf*0.5f;
        if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f; if (b>1.0f) b=1.0f;
    } break;

    // ---- NEPTUNE (case 7) ----
    case 7: {
        float band = sinf(lat * 4.0f + n*1.0f) * 0.08f; // subtle dark bands
        r = 0.10f + n*0.08f + band*0.5f; // very low red
        g = 0.22f + n*0.10f + band*0.4f; // low green
        b = 0.80f + n*0.12f + band*0.1f; // dominant blue

        // DARK SPOT — storm feature at lat=0.5, lon=2.5
        float spot_lat = lat - 0.5f;
        float spot_lon = lon - 2.5f;
        while (spot_lon >  PI) spot_lon -= 2.0f*PI; // wrap longitude
        while (spot_lon < -PI) spot_lon += 2.0f*PI;
        float sdist = sqrtf(spot_lat*spot_lat*5.0f + spot_lon*spot_lon*2.0f); // oval distance
        if (sdist < 0.35f) {            // inside dark spot
            float t = (1.0f - sdist/0.35f); t*=t;
            r = r*(1-t) + 0.06f*t; // blend to very dark blue
            g = g*(1-t) + 0.08f*t;
            b = b*(1-t) + 0.45f*t;
        }
        // BRIGHT SCOOTER CLOUD — small white spot near dark spot
        float sc_lat = lat - 0.52f;
        float sc_lon = lon - 3.2f;
        while (sc_lon >  PI) sc_lon -= 2.0f*PI;
        while (sc_lon < -PI) sc_lon += 2.0f*PI;
        float scd = sqrtf(sc_lat*sc_lat*8.0f + sc_lon*sc_lon*4.0f);
        if (scd < 0.18f) {              // inside white cloud
            float t = (1.0f - scd/0.18f); t*=t*0.8f;
            r = r*(1-t) + 0.90f*t; // blend to white
            g = g*(1-t) + 0.92f*t;
            b = b*(1-t) + 0.98f*t;
        }
        if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f; if (b>1.0f) b=1.0f;
    } break;

    default: r=0.6f; g=0.5f; b=0.5f; break; // fallback grey
    }

    glColor3f(r, g, b); // send colour to OpenGL for this vertex
}


// planet_idx = which planet (for colour), radius = sphere size
// stacks = horizontal rings, slices = vertical columns
// self_rot_rad = planet's current spin (offsets texture)
static void draw_realistic_sphere(int planet_idx, float radius,
                                   int stacks, int slices, float self_rot_rad) {
    for (int i = 0; i < stacks; i++) {
        float lat0 = PI * (-0.5f + (float) i      / stacks); // bottom lat of this ring
        float lat1 = PI * (-0.5f + (float)(i+1)   / stacks); // top lat of this ring
        float z0   = sinf(lat0),  zr0 = cosf(lat0); // z and radius at lat0
        float z1   = sinf(lat1),  zr1 = cosf(lat1); // z and radius at lat1

        glBegin(GL_QUAD_STRIP); // draw strip of quads around the ring
        for (int j = 0; j <= slices; j++) {
            float lon = 2.0f * PI * (float)j / slices; // longitude angle
            float x0 = cosf(lon), y0 = sinf(lon);      // unit circle x,y

            // bottom vertex of quad
            glNormal3f(x0*zr0, y0*zr0, z0);             // surface normal (for lighting)
            planet_color(planet_idx, lat0, lon, self_rot_rad); // set colour
            glVertex3f(x0*zr0*radius, z0*radius, y0*zr0*radius); // place vertex

            // top vertex of quad
            glNormal3f(x0*zr1, y0*zr1, z1);
            planet_color(planet_idx, lat1, lon, self_rot_rad);
            glVertex3f(x0*zr1*radius, z1*radius, y0*zr1*radius);
        }
        glEnd();
    }
}

static void draw_atmosphere(int idx, float radius) {
    float ar, ag, ab, thick; // atmosphere colour + thickness
    switch(idx) {
    case 1: ar=0.95f; ag=0.80f; ab=0.30f; thick=0.045f; break; // Venus: thick yellow
    case 2: ar=0.30f; ag=0.55f; ab=1.00f; thick=0.040f; break; // Earth: blue
    case 3: ar=0.80f; ag=0.45f; ab=0.20f; thick=0.025f; break; // Mars: thin orange
    case 4: ar=0.75f; ag=0.60f; ab=0.35f; thick=0.060f; break; // Jupiter: thick
    case 5: ar=0.85f; ag=0.75f; ab=0.45f; thick=0.055f; break; // Saturn
    case 6: ar=0.45f; ag=0.78f; ab=0.85f; thick=0.045f; break; // Uranus: cyan
    case 7: ar=0.20f; ag=0.35f; ab=0.90f; thick=0.045f; break; // Neptune: blue
    default: return;  // Mercury: no atmosphere, exit immediately
    }

    glEnable(GL_BLEND);                    // enable transparency
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);     // additive blend = glow effect
    glDisable(GL_LIGHTING);                // atmosphere self-illuminates
    glDisable(GL_CULL_FACE);               // draw both sides (no back-face culling)
    glDepthMask(GL_FALSE);                 // don't write to depth buffer (transparent)

    int steps = 6; 
    for (int s = 0; s < steps; s++) {
        float t     = (float)s / steps;              // 0.0 = innermost, 1.0 = outermost
        float r_atm = radius * (1.0f + thick*(t+0.5f)); // each layer slightly bigger
        float alpha = 0.08f * (1.0f - t);            // innermost brightest, fades outward

        glColor4f(ar, ag, ab, alpha); // set colour + transparency
        int st = 24, sl = 24;         // lower res sphere (performance)
        for (int i = 0; i < st; i++) {
            float lat0 = PI*(-0.5f+(float)i/st);
            float lat1 = PI*(-0.5f+(float)(i+1)/st);
            float z0=sinf(lat0), zr0=cosf(lat0);
            float z1=sinf(lat1), zr1=cosf(lat1);
            glBegin(GL_QUAD_STRIP);
            for (int j = 0; j <= sl; j++) {
                float lon = 2.0f*PI*(float)j/sl;
                float cx=cosf(lon), cy=sinf(lon);
                glVertex3f(cx*zr0*r_atm, z0*r_atm, cy*zr0*r_atm);
                glVertex3f(cx*zr1*r_atm, z1*r_atm, cy*zr1*r_atm);
            }
            glEnd();
        }
    }

    glDepthMask(GL_TRUE);      // restore depth writing
    glEnable(GL_CULL_FACE);    // restore back-face culling
    glEnable(GL_LIGHTING);     // restore lighting
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // restore normal blend
    glDisable(GL_BLEND);       // turn off transparency
}



static void setup_lighting(void) {
    GLfloat pos[]  = { 0.0f,0.0f,0.0f,1.0f }; // w=1 = positional light (at origin = sun)
    GLfloat amb[]  = { 0.04f,0.04f,0.06f,1.0f }; // very dark ambient (space is dark)
    GLfloat diff[] = { 1.0f, 0.95f,0.85f,1.0f }; // warm white sunlight
    GLfloat spec[] = { 0.8f, 0.8f, 0.8f, 1.0f }; // specular highlight colour
    glLightfv(GL_LIGHT0, GL_POSITION, pos); // place light at sun
    glLightfv(GL_LIGHT0, GL_AMBIENT,  amb); // set ambient level
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  diff);// set diffuse colour
    glLightfv(GL_LIGHT0, GL_SPECULAR, spec);// set specular colour
    glEnable(GL_LIGHT0);    // turn light on
    glEnable(GL_LIGHTING);  // enable lighting calculations
}



void scene_init(void) {
    glEnable(GL_DEPTH_TEST);    // closer objects hide farther ones
    glDepthFunc(GL_LESS);       // draw pixel only if closer than existing
    glEnable(GL_CULL_FACE);     // skip drawing back-faces of spheres
    glCullFace(GL_BACK);        // cull the back face
    glFrontFace(GL_CCW);        // front face = counter-clockwise winding

    glEnable(GL_COLOR_MATERIAL);               // glColor3f controls material colour
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE); // affects both ambient+diffuse

    GLfloat matSpec[] = { 0.3f,0.3f,0.3f,1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR,  matSpec); // specular shine colour
    glMaterialf(GL_FRONT,  GL_SHININESS, 28.0f);   

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // default transparency blend

    setup_lighting(); 

    unsigned int s = 99999u; // fixed seed = same layout every run
    for (int i = 0; i < 280; i++) {
        s = s * 1664525u + 1013904223u;               // advance random
        asteroid_radii[i]  = 6.0f + (float)(s & 0xFF) / 200.0f; // radius between Mars & Jupiter
        s = s * 1664525u + 1013904223u;
        asteroid_angles[i] = (float)(s & 0xFFFF) / 10430.0f;    // random start angle
        asteroid_speeds[i] = 0.08f / asteroid_radii[i];          // outer = slower (Kepler's law)
    }
}


void scene_update(float dt) {
    float target = (focused_planet >= 0) ? 3.8f : 1.0f; // zoom in when planet focused
    focus_scale += (target - focus_scale) * dt * 5.0f;   // smooth lerp toward target

    if (dt > 0) {
        for (int i = 0; i < 280; i++) {
            asteroid_angles[i] += asteroid_speeds[i] * dt * sim_speed; // advance angle
            if (asteroid_angles[i] > 2.0f * PI)
                asteroid_angles[i] -= 2.0f * PI; // wrap angle back to 0 after full orbit
        }
    }
}

static void draw_stars(void) {
    glDisable(GL_LIGHTING); // stars are self-lit
    glPointSize(1.5f);      // star dot size
    unsigned int s = 12345u; // fixed seed = same stars every frame
    glBegin(GL_POINTS);
    for (int i = 0; i < 800; i++) {
        s = s * 1664525u + 1013904223u;
        float x = ((float)(s & 0xFFFF) / 32768.0f - 1.0f) * 40.0f; // -40 to +40 range
        s = s * 1664525u + 1013904223u;
        float y = ((float)(s & 0xFFFF) / 32768.0f - 1.0f) * 40.0f;
        s = s * 1664525u + 1013904223u;
        float z = ((float)(s & 0xFFFF) / 32768.0f - 1.0f) * 40.0f;
        s = s * 1664525u + 1013904223u;
        float tint = (float)(s & 0xFF) / 255.0f; // random warm/cool tint
        glColor3f(0.85f + tint*0.15f,           // red channel
                  0.85f + tint*0.10f,           // green channel
                  0.85f + (1.0f-tint)*0.15f);   // blue (inverse tint = blue-white stars)
        glVertex3f(x, y, z); // place star
    }
    glEnd();
    glEnable(GL_LIGHTING); 
}

static void draw_orbit(Planet *p) {
    glDisable(GL_LIGHTING);
    glColor3f(0.15f,0.20f,0.30f); // dim blue-grey orbit line
    glBegin(GL_LINE_LOOP);         // closed loop
    for (int i = 0; i < 360; i++) {
        float t = i * PI / 180.0f;               // angle in radians
        glVertex3f(p->orbit_a * cosf(t), 0.0f,  // x = semi-major × cos(t)
                   p->orbit_b * sinf(t));         // z = semi-minor × sin(t) → ellipse
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

static void draw_sun(void) {
    GLfloat emit[]   = { 1.0f,0.88f,0.20f,1.0f }; // yellow emission colour
    GLfloat noemit[] = { 0.0f,0.0f, 0.0f, 1.0f }; // zero emission (reset)

    glMaterialfv(GL_FRONT, GL_EMISSION, emit); // sun glows regardless of light direction
    glColor3f(1.0f,0.90f,0.25f);               // yellow-orange colour
    glPushMatrix();
        glRotatef(sun_self_rot, 0.0f,1.0f,0.0f); // spin sun slowly
        glutSolidSphere(0.8, 40, 40);             // draw solid sphere radius=0.8
    glPopMatrix();
    glMaterialfv(GL_FRONT, GL_EMISSION, noemit); // reset emission (planets shouldn't glow)

   
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE); // additive blend = glow adds light
    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glDepthMask(GL_FALSE); 
    int steps = 5;
    for (int s = 0; s < steps; s++) {
        float t = (float)s / steps;            // 0 = innermost, 1 = outermost
        float cr = 0.8f * (1.0f + 0.08f*(t+0.5f)); // slightly larger each layer
        float alpha = 0.10f * (1.0f - t);          // fades outward
        glColor4f(1.0f, 0.75f + t*0.1f, 0.10f, alpha); // orange to yellow-white glow
        glutSolidSphere(cr, 30, 30);
    }
    glDepthMask(GL_TRUE);
    glEnable(GL_CULL_FACE);
    glEnable(GL_LIGHTING);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // restore normal blend
    glDisable(GL_BLEND);
}


static void draw_rings(Planet *p) {
    glEnable(GL_BLEND);         // rings are semi-transparent
    glDisable(GL_CULL_FACE);    // see rings from both above and below
    glRotatef(p->ring_tilt, 1.0f,0.0f,0.0f); // tilt ring plane (Saturn=27°, Uranus=97°)

    int bands = 24; // number of concentric ring bands
    for (int band = 0; band < bands; band++) {
        float t0 = (float)band      / bands; // inner edge (0.0 to 1.0)
        float t1 = (float)(band+1) / bands;  // outer edge
        float r0 = p->ring_inner + (p->ring_outer - p->ring_inner) * t0; // inner radius
        float r1 = p->ring_inner + (p->ring_outer - p->ring_inner) * t1; // outer radius

        // alpha pattern: sinf creates Cassini-division-like density gaps
        float alpha = 0.08f + 0.55f * sinf(t0 * PI)
                      * (0.4f + 0.6f * fabsf(sinf(t0 * PI * 4)));
        glColor4f(p->r, p->g * 0.85f, p->b * 0.5f, alpha); // ring colour from planet base colour

        glBegin(GL_QUAD_STRIP); // strip of quads going around the ring
        for (int i = 0; i <= 80; i++) {          // 80 segments around circle
            float ang = i * PI * 2.0f / 80;     // angle around ring
            glNormal3f(0.0f,1.0f,0.0f);          // normal points up (flat ring)
            glVertex3f(r0 * cosf(ang), 0.0f, r0 * sinf(ang)); // inner vertex
            glVertex3f(r1 * cosf(ang), 0.0f, r1 * sinf(ang)); // outer vertex
        }
        glEnd();
    }
    glDisable(GL_BLEND);
    glEnable(GL_CULL_FACE);
}


static void moon_color(const Moon *m, float lat, float lon) {
    float nx = lon * 2.5f;              // noise x coordinate
    float ny = (lat + PI*0.5f) * 2.5f; // noise y coordinate
    float n  = fnoise(nx, ny);
    float n2 = fnoise(nx*1.8f + 5.1f, ny*1.8f + 3.3f);
    float r, g, b;

    // Earth's Moon — high r,g,b all roughly equal = light grey
    if (m->r > 0.75f && m->g > 0.72f && m->b > 0.65f) {
        float base = 0.38f + n*0.28f + n2*0.10f;   // grey brightness
        float crater = (n < 0.25f) ? 0.60f : 1.0f; // dark craters (low noise = dark)
        float highland = (n > 0.72f) ? 1.18f : 1.0f;// bright highlands
        r = base * crater * highland;
        g = (base - 0.02f) * crater * highland;
        b = (base - 0.05f) * crater * highland;
    }
    // Ganymede — r 0.60-0.70, g 0.50-0.60
    else if (m->r > 0.60f && m->r < 0.70f && m->g > 0.50f && m->g < 0.60f) {
        float base = 0.20f + n*0.12f + n2*0.06f;
        float groove = sinf(lat*8.0f + lon*3.0f) * 0.04f; // grooved terrain lines
        r = base + groove + 0.04f;
        g = base + groove;
        b = base + groove - 0.02f;
    }
    // Callisto — r 0.55-0.65, g 0.50-0.58 (darker, more uniform)
    else if (m->r > 0.55f && m->r < 0.65f && m->g > 0.50f && m->g < 0.58f) {
        float base = 0.26f + n*0.10f + n2*0.05f; // dark, heavily cratered
        r = base + 0.03f;
        g = base + 0.01f;
        b = base - 0.01f;
    }
    // Io — high r+g, low b = yellow; volcanic surface
    else if (m->r > 0.85f && m->g > 0.80f && m->b < 0.30f) {
        if (n < 0.18f) {
            r = 0.06f + n*0.10f; g = 0.05f + n*0.08f; b = 0.04f + n*0.06f; // black lava
        } else if (n < 0.40f) {
            r = 0.75f + n2*0.15f; g = 0.22f + n2*0.12f; b = 0.05f + n2*0.04f; // red sulphur
        } else if (n < 0.65f) {
            r = 0.88f + n2*0.10f; g = 0.78f + n2*0.10f; b = 0.10f + n2*0.08f; // yellow sulphur
        } else {
            r = 0.90f + n2*0.08f; g = 0.88f + n2*0.08f; b = 0.72f + n2*0.10f; // white SO2 frost
        }
    }
    // Europa — very high r+g+b = icy white, with cracks
    else if (m->r > 0.75f && m->g > 0.85f && m->b > 0.90f) {
        r = 0.82f + n*0.10f; // bright white-blue ice
        g = 0.86f + n*0.08f;
        b = 0.90f + n*0.06f;
        float crack = sinf(lat*12.0f + lon*7.0f + n*3.0f)  // intersecting sine waves
                    * sinf(lat*7.0f  - lon*11.0f + n2*2.0f);// make crack network
        if (crack < -0.35f) { // where waves cross negatively = crack location
            float t = (-crack - 0.35f) / 0.65f;
            r = r*(1-t) + 0.62f*t; // blend to brownish crack colour
            g = g*(1-t) + 0.38f*t;
            b = b*(1-t) + 0.28f*t;
        }
    }
    // Phobos — r 0.65-0.75, g 0.60-0.70 (dark reddish-grey)
    else if (m->r > 0.65f && m->r < 0.75f && m->g > 0.60f && m->g < 0.70f) {
        if (n > 0.52f) {
            float base = 0.55f + n*0.20f; // bright surface
            r = base; g = base - 0.02f; b = base - 0.05f;
        } else {
            float base = 0.22f + n*0.16f + n2*0.08f; // dark surface
            r = base + 0.04f; g = base; b = base - 0.03f;
        }
    }
    // Deimos — r 0.45-0.55, g 0.43-0.52 (smooth dark grey)
    else if (m->r > 0.45f && m->r < 0.55f && m->g > 0.43f && m->g < 0.52f) {
        float base = 0.18f + n*0.18f + n2*0.08f;
        float crater = (n < 0.22f) ? 0.55f : 1.0f;        // dark craters
        float bright = (n > 0.80f && n2 > 0.70f) ? 1.6f : 1.0f; // bright ray craters
        r = base * crater * bright + 0.03f;
        g = base * crater * bright;
        b = base * crater * bright - 0.01f;
        if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f;
    }
    // Titan — r>0.83, g>0.55, b<0.30 = orange-haze colour
    else if (m->r > 0.83f && m->g > 0.55f && m->b < 0.30f) {
        float haze = n*0.3f + n2*0.2f;            // thick atmospheric haze
        float band = sinf(lat*4.0f + n*0.8f) * 0.06f; // subtle banding
        r = 0.78f + haze*0.12f + band;    // strong orange
        g = 0.42f + haze*0.10f + band*0.5f;
        b = 0.08f + haze*0.06f;           // very little blue
        if (r>1.0f) r=1.0f;
    }
    // Triton — r 0.50-0.70, g>0.70, b>0.75 = icy blue-grey
    else if (m->r > 0.50f && m->g > 0.70f && m->b > 0.75f) {
        float base = 0.62f + n*0.18f;
        float pink = n2 * 0.20f;       // slight pink tint (nitrogen ice)
        r = base + pink*0.25f;
        g = base + pink*0.05f - 0.05f;
        b = base - pink*0.10f + 0.05f;
        if (lat < -0.8f && n2 < 0.30f) { r*=0.55f; g*=0.52f; b*=0.50f; } // south pole dark
        if (r>1.0f) r=1.0f; if (g>1.0f) g=1.0f; if (b>1.0f) b=1.0f;
    }
    else {
        // generic fallback — grey with craters
        float base = m->r*0.5f + n*0.25f + n2*0.10f;
        float crater = (n < 0.24f) ? 0.65f : 1.0f;
        r = (base + 0.02f) * crater;
        g = (base)         * crater;
        b = (base - 0.03f) * crater;
    }

    // clamp all channels to valid 0-1 range
    if (r<0.0f) r=0.0f; if (r>1.0f) r=1.0f;
    if (g<0.0f) g=0.0f; if (g>1.0f) g=1.0f;
    if (b<0.0f) b=0.0f; if (b>1.0f) b=1.0f;
    glColor3f(r, g, b); // send colour to OpenGL
}

static void draw_moon_sphere(const Moon *m, int stacks, int slices) {
    float radius = m->radius;
    for (int i = 0; i < stacks; i++) {
        float lat0 = PI * (-0.5f + (float) i      / stacks);
        float lat1 = PI * (-0.5f + (float)(i+1)   / stacks);
        float z0   = sinf(lat0), zr0 = cosf(lat0);
        float z1   = sinf(lat1), zr1 = cosf(lat1);
        glBegin(GL_QUAD_STRIP);
        for (int j = 0; j <= slices; j++) {
            float lon = 2.0f * PI * (float)j / slices;
            float cx = cosf(lon), cy = sinf(lon);
            glNormal3f(cx*zr0, cy*zr0, z0); // normal for lighting
            moon_color(m, lat0, lon);        // set colour
            glVertex3f(cx*zr0*radius, z0*radius, cy*zr0*radius); // bottom vertex
            glNormal3f(cx*zr1, cy*zr1, z1);
            moon_color(m, lat1, lon);
            glVertex3f(cx*zr1*radius, z1*radius, cy*zr1*radius); // top vertex
        }
        glEnd();
    }
}



static void draw_moon(Moon *m) {
    // draw orbit ring (64-point circle)
    glDisable(GL_LIGHTING);
    glColor3f(0.3f,0.3f,0.4f); // dim grey-blue orbit line
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 64; i++) {
        float t = i * PI * 2.0f / 64;
        glVertex3f(m->orbit_r * cosf(t), 0.0f, m->orbit_r * sinf(t)); // circle point
    }
    glEnd();
    glEnable(GL_LIGHTING);

    glPushMatrix(); // save planet's coordinate system
        glRotatef(m->angle, 0.0f,1.0f,0.0f); // rotate by moon's current angle
        glTranslatef(m->orbit_r, 0.0f, 0.0f); // move out to orbit radius
        // now at moon's position — draw it
        GLfloat matSpec[] = { 0.08f,0.08f,0.08f,1.0f };
        glMaterialfv(GL_FRONT, GL_SPECULAR, matSpec); // low shine (rocky surface)
        draw_moon_sphere(m, 20, 20);                  // 20x20 resolution sphere
        GLfloat matSpec2[] = { 0.3f,0.3f,0.3f,1.0f };
        glMaterialfv(GL_FRONT, GL_SPECULAR, matSpec2); // restore shine
    glPopMatrix(); // restore planet's coordinate system
}


static void draw_label(const char *text, float wx, float wy, float wz) {
    glDisable(GL_LIGHTING);    // text is self-lit
    glDisable(GL_DEPTH_TEST);  // always visible (not hidden behind planet)
    glColor3f(0.85f, 0.85f, 1.0f); // light blue-white text
    glRasterPos3f(wx, wy, wz);     // position label in 3D space
    while (*text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *text++); // draw each character
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}



static void draw_planet(int idx) {
    Planet *p = &planets[idx];              // pointer to this planet's data
    int     is_focused = (focused_planet == idx); // is user looking at this planet
    float   scale      = is_focused ? focus_scale : 1.0f; // zoom if focused

    if (!solo_render) draw_orbit(p); // draw orbit ellipse 

    glPushMatrix(); // save world coordinate system
        // calculate planet's world position from orbital angle
        float wx = p->orbit_a * cosf(p->angle * PI / 180.0f); // x on ellipse
        float wz = p->orbit_b * sinf(p->angle * PI / 180.0f); // z on ellipse

        glTranslatef(wx, 0.0f, wz);             // move to planet's orbital position
        glRotatef(p->axial_tilt, 0.0f, 0.0f, 1.0f); // tilt planet's axis
        glRotatef(p->self_rot,   0.0f, 1.0f, 0.0f);  // spin planet on its axis

        if (is_focused) glScalef(scale, scale, scale); // zoom in smoothly if focused

        int stacks = is_focused ? 64 : 40; // higher detail when focused
        int slices  = is_focused ? 64 : 40;
        float self_rot_rad = p->self_rot * PI / 180.0f; // convert spin angle to radians

        draw_realistic_sphere(idx, p->planet_r, stacks, slices, self_rot_rad); // draw planet surface
        draw_atmosphere(idx, p->planet_r);  // draw atmosphere glow on top

        if (p->has_rings) draw_rings(p);    // draw rings if Saturn or Uranus

        // draw moons (only when focused, show_all_moons=true, or in solo view)
        for (int mi = 0; mi < p->moon_count; mi++) {
            if (is_focused || show_all_moons || solo_render)
                draw_moon(&p->moons[mi]);
        }
    glPopMatrix(); 

    // draw floating name label above planet
    if (show_labels) {
        float lx = p->orbit_a * cosf(p->angle * PI / 180.0f);
        float lz = p->orbit_b * sinf(p->angle * PI / 180.0f);
        draw_label(p->name, lx, p->planet_r * 1.4f + 0.15f, lz); // place above surface
    }
}


// draw_asteroids — 280 points forming the asteroid belt
// between Mars (r≈5.2) and Jupiter (r≈7.5)

static void draw_asteroids(void) {
    glDisable(GL_LIGHTING);
    glPointSize(1.2f); // small dot per asteroid
    unsigned int s = 99999u; // same seed as init → same colour per asteroid
    glBegin(GL_POINTS);
    for (int i = 0; i < 280; i++) {
        s = s * 1664525u + 1013904223u;
        float br = 0.3f + (float)(s & 0xFF) / 400.0f; // random brightness per asteroid
        glColor3f(br, br*0.9f, br*0.7f); // warm grey-brown colour
        s = s * 1664525u + 1013904223u;
        float y = (float)(s & 7) * 0.02f - 0.07f; // slight vertical scatter (±0.07)
        glVertex3f(asteroid_radii[i] * cosf(asteroid_angles[i]), // x position on orbit
                   y,                                            // slight y offset
                   asteroid_radii[i] * 0.96f * sinf(asteroid_angles[i])); // z slightly squished = slight ellipse
    }
    glEnd();
    glEnable(GL_LIGHTING);
}



void scene_draw(void) {
    setup_lighting(); // re-place light at sun origin every frame
    draw_stars();     // background star field first

    if (!solo_render) {
        // FULL VIEW — draw everything
        draw_asteroids();
        draw_sun();
        for (int i = 0; i < NUM_PLANETS; i++)
            draw_planet(i); // draw all 8 planets
    } else {
        // SOLO VIEW (right panel) — only draw the focused planet
        if (focused_planet >= 0)
            draw_planet(focused_planet);
    }
}

// setters/getters for show_labels flag (called from input.cpp when L key pressed)
void scene_set_show_labels(int v) { show_labels = v; }
int  scene_get_show_labels(void)  { return show_labels; }