#ifndef HEADER_H
#define HEADER_H


#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
# include <fcntl.h>
#include <errno.h>
#include "mlx.h"
#include "lib/libft/libft.h"
#include <assert.h>
#include "lib/gnl/get_next_line.h"

# define ESCAPE 65307
#ifndef M_PI
# define M_PI 3.14159265358979323846
#endif
#define EPSILON 0.00001
#define MAX_OBJECTS 10
#define MAX_INTERSECTIONS (MAX_OBJECTS * 2)
#define MAX_LIGHTS 3
#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define HSIZE 800
#define VSIZE 800


typedef struct s_tuple
{
    double x;
    double y;
    double z;
    double w;
}   t_tuple;

typedef struct s_matrix
{
    int         rows;
    int         colums;
    double      array[4][4];
    bool        valid;
}   t_matrix;

typedef struct s_ray{
        t_tuple   origin;
        t_tuple   direction;
        bool      valid;
} t_ray;

typedef struct s_color
{
    double red;
    double green;
    double blue;
} t_color;

typedef struct s_canvas
{
    int width;
    int height;
//     t_color pixel[MAX_WIDTH * MAX_HEIGHT];
} t_canvas;

typedef enum e_patrn_type
{
	NONE,
	STRIPE,
	GRADIENT,
        RING,
        CHECKER,
}	t_patrn_type;

typedef struct s_pattern
{
        t_color a;
        t_color b;
        bool valid;
        t_matrix        transform_pat;
        t_patrn_type	type;
        // t_color  (*at)(struct s_pattern *pattern, t_tuple point); // function pointer (concrete pattern)
}       t_pattern;

typedef struct s_material {
    t_color color;
    double diffuse;
    double specular;
    double shininess;
    double      reflective;
    t_pattern pattern;
} t_material;

typedef struct s_texture
{
    void    *img;
    char    *addr;
    int     width;
    int     height;
    int     bpp;
    int     line_len;
    int     endian;
}   t_texture;

typedef struct s_sphere
{
        t_material      material;
        t_matrix        transform_s;
        t_tuple         center;
        double          radius;
        bool            valid;
        int             id;
        bool    texture;
        t_texture       img;
        t_texture       bump_img;
}       t_sphere;

typedef struct s_cylinder
{
        t_tuple   center;
        t_tuple  direction;
        bool        valid;
        double      radius;
        double      height;
        t_matrix  transform_c;
        double      minimum;;
        double      maximum;
        int      closed;
        t_material material;
        bool    texture;
        t_texture       img;
        t_texture       bump_img;
}       t_cylinder;

typedef struct s_cone
{
        t_tuple   center;
        t_tuple  direction;
        bool        valid;
        double      radius;
        double      height;
        t_matrix  transform_c;
        double      minimum;;
        double      maximum;
        int      closed;
        t_material material;
        bool    texture;
        t_texture       img;
        t_texture       bump_img;
}       t_cone;

typedef struct  s_plane
{
        int             id;
        t_matrix        transform_p;
        t_material      material;
        t_tuple         point;
        t_tuple         normal;
        bool            valid;
        bool    texture;
        t_texture       img;
        t_texture       bump_img;
}       t_plane;

typedef struct s_light {
        t_tuple position;
        t_color intensity;
} t_light;

typedef enum s_type
{
        SPHERE,   //0
        PLANE,    //1
        CYLINDER, //2
        CONE      //3
}       t_type;

typedef union s_shape
{
        t_sphere        sp;
        t_plane         pl;
        t_cylinder      cyl;
        t_cone          cone;
}       t_shape;

typedef struct s_object
{
        t_type type;
        t_shape    shape;
        bool    valid;
}       t_object;

typedef struct s_intersection{
        double          t;
        t_object         object;
        bool        valid;
}       t_intersection;


typedef struct s_intersections
{
        int             count;
        t_intersection    items[MAX_INTERSECTIONS];
        bool        valid;
}       t_intersections;

typedef struct s_camera
{
        double  pixel_size;
        double  half_width;
        double  half_height;
        double  field_of_view;
        t_tuple point;
        t_tuple direction;
        t_matrix        transform_c;
}       t_camera;


typedef struct s_comps
{
        t_object        obj;
        t_material      material;
        double          t;
        t_tuple         p;
        t_tuple         eyev;
        t_tuple         normalv;
        t_tuple         over_point;
        t_tuple          reflectv;
        bool            inside;
        bool    texture;
        t_texture       img;
        t_texture       bump_img;
}       t_comps;

typedef struct s_world
{
        t_camera        camera;
        t_color         ambient;
        t_object        obj[MAX_OBJECTS];
        t_light         light[MAX_LIGHTS];
        int             ambient_count;
        int             camera_count;
        int             light_count;
        int             count;
        bool            valid;
}       t_world;


////////////

typedef struct s_list
{
        void            *content;
        void            (*free_function)(void *);
        struct s_list   *next;
}       t_list;

typedef struct s_mlx
{
	void	*mlx;
	void	*win;
        void    *img;
        char    *addr;
        int     bpp;
        int     line_len;
        int     endian;
}       t_mlx;

typedef struct s_uv
{
    double u;
    double v;
}   t_uv;

typedef struct s_data
{
        int     fd;
        t_mlx   mlxb;
        t_world         world;
}       t_data;


//
void     circle(void);
void    clock(void);
void     whole_scene(void);
void     scene_plane(void);
void     reflection_scene(void);
void print_color(const char *label, t_color t);
//

void				ft_bzero(void *s, size_t n);
void				*ft_calloc(size_t nmemb, size_t size);
size_t				ft_strlen(const char *s);

t_tuple   point(double x, double y, double z);
t_tuple   vector(double x, double y, double z);
bool    scalars_equal(double a, double b);
t_tuple   subtract_tuples(t_tuple p2, t_tuple p1);
t_tuple   adding_tuples(t_tuple p2, t_tuple p1);
t_tuple   negate(t_tuple t) ;
t_tuple   multiply_scalar(t_tuple t, double scalar);
t_tuple   divide_scalar(t_tuple t, double scalar);
double  magnitude(t_tuple v);
t_tuple   normalize(t_tuple v);
double  dot_product(t_tuple a, t_tuple b);
t_tuple   cross(t_tuple a, t_tuple b);
bool    tuple_equal(t_tuple a, t_tuple b);



// color   f_color(double r, double g, double b);
// color   add_color(color c1, color c2);
// color   subtract_color(color c1, color c2);
// color   multiply_color(color c, double scalar);
// color   hadamard_product(color c1, color c2);
// canvas f_canvas(int width, int height);
// void    write_pixel(canvas *c, int x, int y, color col);
// color   pixel_at(canvas *c, int x, int y);
// void free_canvas(canvas *c);

//color

t_color testcolor(double red, double green, double blue);
t_color addition_color(t_color firt_color, t_color sec_color);
t_color substract_color(t_color firt_color, t_color sec_color);
t_color multiply_color(t_color color, double coeff);
t_color multiply_two_color(t_color firt_color, t_color sec_color);
// t_canvas create_canvas(int w, int h);
// t_color read_color_pix(t_canvas *canvas, int x, int y);

void    write_pixel(t_mlx mlx, int x, int y, int color);
int     convert_color(t_color c);

//matrix
t_matrix        create_matrix(int rows, int colums);
t_tuple multi_matrix_tuple(t_matrix m, t_tuple t);
bool    comparing_matrix(t_matrix a, t_matrix b);
t_matrix  multiplying_matrix(t_matrix a, t_matrix b);
t_matrix        transposing_matrix(t_matrix m);
double  determinat_2x2(t_matrix m);
t_matrix  submatrix(t_matrix a, int row, int cols);
double minor_matrix(t_matrix m, int row, int column);
double  cofactor(t_matrix m, int row, int column);
t_matrix  inverse(t_matrix a);
t_matrix  identity_matrix(void);
double det_big_matrix(t_matrix m);
double	c_scalar(t_matrix a, t_matrix b, int i, int j);


//transformation
t_matrix translation(double x, double y, double z);
t_tuple mult_trans(t_tuple p, double x, double y, double z);
t_tuple mult_inverse_trans(t_tuple p, double x, double y, double z);
t_matrix scaling(double x, double y, double z);
t_tuple mult_scaling(t_tuple p, double x, double y, double z);
t_tuple mult_inverse_scaling(t_tuple p, double x, double y, double z);
t_tuple reflection(t_tuple p);
t_matrix rotation_x(double r);
t_matrix rotation_y(double r);
t_matrix rotation_z(double r);
t_tuple mult_rotation(t_tuple p, double r, char axis);
t_matrix shearing(double xy, double xz, double yx, double yz, double zx, double zy);
t_tuple mult_shearing(t_tuple p, double xy, double xz, double yx, double yz, double zx, double zy);


//sphere
t_ray           creat_ray(t_tuple p, t_tuple v);
t_tuple         position(t_ray r, double t);
t_intersections sp_intersect(t_sphere s, t_ray r);
void            calculet_discriminat(t_intersections *xs, double a, double b, double c);
t_intersections ff_intersections(int count, t_intersection *list);
t_intersection  ff_intersection(double t, t_object obj);
t_intersection  hit(t_intersections xs);
t_ray           transform(t_ray r, t_matrix m);
void  create_sphere(t_data *d, t_tuple center, t_color color, double diameter);

//clean
void	ft_free(void **s);
int	ft_close(int keycode, t_data *d);
int	handle_window_close(t_data *d);
void	put_null(t_data *d);
void    *add_list(t_list **head, size_t size);
void    free_list(t_list **list);

///light
t_tuple normal_at_sphere(t_tuple p);
t_tuple sp_normal_at(t_matrix tr, t_tuple world_point);
t_tuple reflect(t_tuple in, t_tuple normal);
t_light point_light(t_tuple position, t_color intensity);

// t_color lighting(t_material m,t_object object, t_light light,
//                  t_tuple point, t_tuple eyev, t_tuple normalv, bool in_shadow);
t_color	lighting(t_world w, t_light light, t_comps c, bool in_shadow);
t_material material(void);
// t_tuple normal_at(t_object s, t_tuple world_point);


//world
t_world         creat_world(t_object *obj, t_light light, int count);
t_world         default_world(void);
t_intersections intersect_world(t_world w, t_ray r);
t_comps         prepare_computations(t_intersection i, t_ray r);
t_color         shade_hit(t_data *d, t_comps c, int remaining);
t_color         color_at(t_data *d, t_ray r, int remaining);
t_matrix        view_transform(t_data *d, t_tuple from, t_tuple direction);
t_matrix        default_view_tranform(void);
t_camera        camera(double field_of_view);
void            render(t_data *data);
t_ray           ray_for_pixel(t_camera c, double x, double y);
t_object        creat_obj(t_type type, t_sphere sp);
void	bump_map(t_comps *c);


//plane
t_intersections intersect(t_object obj, t_ray r);
// t_tuple normal_at(t_object obj, t_tuple p);
t_tuple normal_at(t_object obj, t_tuple world_point);
t_tuple pl_normal_at(void);
t_object        plane_obj(t_plane pl);
t_intersections pl_intersect(t_plane pl, t_ray r);


t_object    test_shape(t_type type);
void        set_transform(t_object *obj, t_matrix t);
void print_ray(t_ray r);
void print_tuple(const char *label, t_tuple t);

//shadow
bool is_shadowed(t_world world, t_tuple point, t_light light);
// t_color lighting_srf_shadow(void);

//reflection
t_color reflected_color(t_data *d, t_comps c, int remaining);


//patters
t_pattern stripe_pattern(t_color a, t_color b);
t_color stripe_at(t_pattern pattern, t_tuple point);
t_color	gradient_pattern(t_pattern gradient, t_tuple point);
t_color	ring_pattern(t_pattern pattern, t_tuple point);
t_matrix	get_object_transform(t_object object);
t_color	get_pattern_color(t_pattern pattern, t_tuple p, t_tuple world_point);
t_color	pattern_at_shape(t_pattern pattern, t_object object,
	t_tuple world_point);


// void test1(void);
// void test2(void);
// void test3(void);
t_color pattern_at_shape(t_pattern pattern, t_object object, t_tuple world_point);

//cylinder
t_intersections        cyl_intersect(t_cylinder cyl, t_ray r);
// t_cylinder create_cylinder(t_tuple c, t_tuple d, double diameter, double height);
void    init_xs_cyl(t_intersections *xs, t_cylinder cyl);
t_tuple local_normal(t_cylinder cyl, t_tuple point);
int check_cap(t_ray r, double t);
t_intersections intersect_caps(t_cylinder cyl, t_ray r, t_intersections xs);

//parsing
void    parse_data(t_data *data, int argc, char **argv);
void	ft_clean(t_data **data);
void	print_error(char *msg);
void	ft_destroy(t_data *data, char *msg);
bool    ft_msg(char *msg, char c);
void  *ft_malloc(size_t size, int flag, void *content, void (*fun)(void *));
void	free_arr(void *ptr);
bool    fill_camera(t_data *d, char *line);
bool    fill_light(t_data *d, char *line);
bool    fill_ambient(t_data *d, char *line);
bool    fill_sphere(t_data *d, char *line);
bool    fill_plane(t_data *d, char *line);
double  ft_atof(char *str, bool *flag);
bool    validate_numbers(char *line);
double  ft_atof(char *str, bool *flag);
t_matrix        c_matrix(t_tuple left, t_tuple true_up, t_tuple forward);
bool    fill_cylinder(t_data *d, char *line);
void    print_scene(t_data data);

void  add_world(t_data *d, void *obj, t_type type);
bool    parse_extra_args(t_data *d, char *str, void *obj, t_type type);
bool    parse_color(char *str, t_color *color);
bool    parse_double(char *str, double *nbr);
bool    parse_point(char *str, t_tuple *conter);
bool    parse_vector(char *str, t_tuple *conter);
bool    fill_cone(t_data *d, char *line);

void print_matrix(t_matrix m);
t_tuple local_normal_at(t_cylinder cyl, t_tuple point);

//cone
t_intersections        cone_intersect(t_cone cone, t_ray r);
// t_cone creat_cone(t_tuple center, t_tuple direction, double angle, double height);
void    init_xs_cone(t_intersections *xs, t_cone cone);
t_intersections intersect_caps_cone(t_cone cone, t_ray r, t_intersections xs);
t_tuple cone_normal_at(t_cone cone, t_tuple point);


t_tuple         transform_normal(t_comps *c);
bool       load_images(t_data *d, t_texture *img, char *file_name);
// texture/bump helpers
t_uv    compute_uv(t_comps c);
t_color sample_normal_map(t_uv uv, t_texture img);
t_color rgb_to_unit(t_color c);
bool    parse_texture(t_data *d, t_texture *bump, t_texture *img, char *str);
t_uv	spherical_map(t_comps c);
t_uv	planar_map(t_comps c);
t_uv	cylindrical_map(t_comps c);
t_tuple	rgb_to_normal(t_color c);

// t_matrix transf_ma(double theta, t_matrix u_cross, t_matrix u_cross_squared);
// t_matrix rodrigues_formula(t_tuple final_dir, t_tuple ini_vector);
t_matrix        rodrigues_formula(t_tuple old, t_tuple vec);
t_matrix        rodrigues_matrix(double angle, t_matrix m, t_matrix mm);
void	calculate_discriminant(t_intersections *xs, double a,
					double b, double c);


#endif