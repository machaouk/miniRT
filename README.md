# miniRT

A ray tracer written in C with **MiniLibX**.

The project renders 3D scenes described in simple `.rt` files: it casts one ray per pixel from a camera, finds the closest intersection with the scene objects, and computes the final color with Phong lighting, shadows, reflections, patterns, textures and bump maps.

<p align="center">
  <img src="textures/assets/room-cylinder.png" width="600" height="598" alt="room-cylinder" />
</p>

---

# Features

* Primitives: **sphere**, **plane**, **cylinder**, **cone**
* Camera with configurable position, direction and field of view
* Ambient light and point light with adjustable brightness and color
* Phong lighting (ambient, diffuse, specular)
* Hard shadows
* Reflective surfaces
* Procedural patterns (checker)
* XPM textures and bump (normal) maps
* Scene file parser with error handling

---

# Build & Run

Requires `cc`, `make`, **MiniLibX** (`libmlx`), and the X11 / Xext libraries (`sudo apt install libx11-dev libxext-dev`).

## Option 1: MiniLibX already installed

```bash
git clone https://github.com/machaouk/miniRT.git
cd miniRT
make
./minirt scenes/room_cylinders.rt
```

## Option 2: Clone MiniLibX inside the project

```bash
git clone https://github.com/machaouk/miniRT.git
cd miniRT

# 1. Clone MiniLibX in lib/ and build it
git clone https://github.com/42Paris/minilibx-linux.git lib/minilibx-linux
make -C lib/minilibx-linux

# 2. Build miniRT against it
make CFLAGS="-Wall -Wextra -Werror -Ilib/minilibx-linux" \
     LIBS="-Llib/minilibx-linux -lmlx -lX11 -lXext -O3"

# 3. Run
./minirt scenes/room_cylinders.rt
```

---

# Scene Format

A scene is a `.rt` file. It needs at least one ambient light (`A`), one camera (`C`), one light (`L`) and one object.

| Id | Element | Parameters |
|----|---------|------------|
| `A` | Ambient light | `ratio` `R,G,B` |
| `C` | Camera | `x,y,z` `nx,ny,nz` `fov` |
| `L` | Point light | `x,y,z` `ratio` `R,G,B` |
| `sp` | Sphere | `center` `diameter` `R,G,B` |
| `pl` | Plane | `point` `normal` `R,G,B` |
| `cy` | Cylinder | `center` `axis` `diameter` `height` `R,G,B` |
| `co` | Cone | `center` `axis` `diameter` `height` `R,G,B` |

Objects accept optional attributes at the end of the line:

| Attribute | Meaning |
|-----------|---------|
| `ref:` `spec:` `diff:` | Reflection, specular and diffuse values |
| `patt:CHECKER:R,G,B:R,G,B` | Checker pattern with two colors |
| `texture:PATH` | XPM texture |
| `bump:PATH` | XPM bump / normal map |

## Example

```rt
A   0.25 255,255,255
C   0,2,-7  0,0,1  60
L   0,1,-5  1.0  255,255,255

pl  0,0,0  0,1,0  0,0,0  patt:CHECKER:255,255,255:0,0,0
cy  0,0.5,-1  0,1,0  1 2  159,193,181
co  -2,2,1  0,1,0  4 2  233,178,190
sp  1,1,3  2  232,214,183
```

See [`scenes/usage.rt`](scenes/usage.rt) for a commented reference.

---

# Planets

Every planet is a sphere with a diffuse texture and a bump map from `textures/`.

<table align="center">
  <tr>
    <td align="center">
      <img src="textures/assets/sun.png" width="400" height="370" alt="Sun"><br>
      <b>Sun</b> (<code>scenes/planets/sun.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/mercury.png" width="400" height="370" alt="Mercury"><br>
      <b>Mercury</b> (<code>scenes/planets/mercury.rt</code>)
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="textures/assets/venus.png" width="400" height="370" alt="Venus"><br>
      <b>Venus</b> (<code>scenes/planets/venus.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/earth.png" width="400" height="370" alt="Earth"><br>
      <b>Earth</b> (<code>scenes/planets/earth.rt</code>)
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="textures/assets/moon.png" width="400" height="370" alt="Moon"><br>
      <b>Moon</b> (<code>scenes/planets/moon.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/mars.png" width="400" height="370" alt="Mars"><br>
      <b>Mars</b> (<code>scenes/planets/mars.rt</code>)
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="textures/assets/jupiter.png" width="400" height="370" alt="Jupiter"><br>
      <b>Jupiter</b> (<code>scenes/planets/jupiter.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/saturn.png" width="400" height="370" alt="Saturn"><br>
      <b>Saturn</b> (<code>scenes/planets/saturn.rt</code>)
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="textures/assets/uranus.png" width="400" height="370" alt="Uranus"><br>
      <b>Uranus</b> (<code>scenes/planets/uranus.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/neptune.png" width="400" height="370" alt="Neptune"><br>
      <b>Neptune</b> (<code>scenes/planets/neptune.rt</code>)
    </td>
  </tr>
</table>

---

# Objects

Primitives, patterns, textures, bump maps, shadows and lights.

<table align="center">
  <tr>
    <td align="center">
      <img src="textures/assets/cone.png" width="400" height="370" alt="Textured Cones"><br>
      <b>Textured Cones</b> (<code>scenes/cone.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/cylinder.png" width="400" height="370" alt="Textured Cylinders"><br>
      <b>Textured Cylinders</b> (<code>scenes/cylinder_textures.rt</code>)
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="textures/assets/plane_pattern.png" width="400" height="370" alt="Checker Plane & Primitives"><br>
      <b>Checker Plane & Primitives</b> (<code>scenes/plane_pattern.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/obj_pattern.png" width="400" height="370" alt="Patterns on Objects"><br>
      <b>Patterns on Objects</b> (<code>scenes/obj_pattern.rt</code>)
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="textures/assets/rock.png" width="400" height="370" alt="Rock: Texture + Bump Map"><br>
      <b>Rock: Texture + Bump Map</b> (<code>scenes/rock.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/soft-light.png" width="400" height="370" alt="Soft Light & Reflections"><br>
      <b>Soft Light & Reflections</b> (<code>scenes/soft_light.rt</code>)
    </td>
  </tr>
  <tr>
    <td align="center">
      <img src="textures/assets/snowman.png" width="400" height="370" alt="Snowman & Shadows"><br>
      <b>Snowman & Shadows</b> (<code>scenes/snowman.rt</code>)
    </td>
    <td align="center">
      <img src="textures/assets/tree.png" width="400" height="370" alt="Tree"><br>
      <b>Tree</b> (<code>scenes/tree.rt</code>)
    </td>
  </tr>
</table>

---

# How It Works

## Ray casting

For every pixel, a ray is shot from the camera through the image plane (the field of view sets how wide the plane is). Each ray is tested against every object, and the closest hit in front of the camera is kept. That hit gives us a point, a surface normal and the object's material.

* **Sphere**: solving a quadratic equation (the ray meets the sphere in 0, 1 or 2 points)
* **Plane**: a single linear equation, `t = ((P - O) · N) / (D · N)`
* **Cylinder / Cone**: a quadratic equation for the curved side, then a check that the hit lies within the height

## Lighting (Phong model)

The color of a point is the sum of three parts:

```text
color = ambient + diffuse + specular
```

* **Ambient**: a constant base light so nothing is completely black.
* **Diffuse**: depends on the angle between the surface normal and the direction to the light. Surfaces facing the light are bright, surfaces turned away get darker (`max(0, N · L)`).
* **Specular**: the shiny highlight. It is strongest when the reflected light direction points toward the camera.

The result is multiplied by the object color and the light color and brightness.

## Shadows

From each hit point, a second ray (the shadow ray) is cast toward the light. If any object blocks it before it reaches the light, the point is in shadow and only the ambient light is kept. Since the light is a single point, the shadows are hard-edged.

## Reflections

For reflective materials (`ref:`), a new ray is cast from the hit point in the mirrored direction (`R = D - 2(D · N)N`). The color it finds is mixed into the surface color according to the reflection value. The process repeats for a limited number of bounces so it always ends.

## Patterns

A pattern changes the color of a point depending on its position. For the checker pattern, the point's coordinates are divided into cells, and cells alternate between the two colors:

```text
(floor(x) + floor(y) + floor(z)) is even  ->  color A
                                  odd     ->  color B
```

## Textures

To wrap an image around an object, each hit point is converted to 2D coordinates `(u, v)` between 0 and 1. For a sphere these come from the longitude and latitude of the point. The `(u, v)` coordinates pick a pixel in the XPM image, and its color replaces the object color. This is how the planets get their look.

## Bump mapping

A bump map fakes surface detail (craters, rock cracks, bumps) without adding geometry. The map is read at the same `(u, v)` as the texture, and its color is turned into a small vector that **tilts the surface normal** at that point. The lighting is then computed with this tilted normal, so light and shadow react as if the surface were rough, while the shape stays perfectly smooth.

---

# Authors

Made by [machaouk](https://github.com/machaouk) and [zelgharb](https://github.com/zelgharb) as part of the 42 curriculum.
