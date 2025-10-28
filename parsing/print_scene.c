/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: machaouk <marvin@42.fr>                    #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 17:27:30 by machaouk          #+#    #+#             */
/*   Updated: 2025-10-28 17:27:30 by machaouk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../header.h"

void	print_color(const char *label, t_color t)
{
	printf("%s(%.2f, %.2f, %.2f)\n", label, t.red, t.green, t.blue);
}

void	print_sp(t_data data, int i, int *s, int *p)
{
	if (data.world.obj[i].type == SPHERE)
	{
		printf("Sphere:\n");
		print_tuple("   Center: ", data.world.obj[i].shape.sp.center);
		print_color("    Color: ", data.world.obj[i].shape.sp.material.color);
		printf("    Radius: %.2f\n", data.world.obj[i].shape.sp.radius);
		(*s)++;
	}
	else if (data.world.obj[i].type == PLANE)
	{
		printf("Plane:\n");
		print_tuple("   Point: ", data.world.obj[i].shape.pl.point);
		print_tuple("   Normal: ", data.world.obj[i].shape.pl.normal);
		print_color("   Color: ", data.world.obj[i].shape.pl.material.color);
		(*p)++;
	}
}

void	print_co(t_data data, int i, int *c, int *co)
{
	if (data.world.obj[i].type == CYLINDER)
	{
		printf("Cylinder:\n");
		print_tuple("   Center: ", data.world.obj[i].shape.cyl.center);
		print_tuple("   Normal: ", data.world.obj[i].shape.cyl.direction);
		print_color("   Color: ", data.world.obj[i].shape.cyl.material.color);
		printf("    Height: %.2f\n", data.world.obj[i].shape.cyl.height);
		printf("    Radius: %.2f\n", data.world.obj[i].shape.cyl.radius);
		(*c)++;
	}
	else if (data.world.obj[i].type == CONE)
	{
		printf("CONE:\n");
		print_tuple("   Center: ", data.world.obj[i].shape.cone.center);
		print_tuple("   Normal: ", data.world.obj[i].shape.cone.direction);
		print_color("   Color: ", data.world.obj[i].shape.cone.material.color);
		printf("    Height: %.2f\n", data.world.obj[i].shape.cone.height);
		printf("    Radius: %.2f\n", data.world.obj[i].shape.cone.radius);
		(*co)++;
	}
}

void	print_objct(t_data data)
{
	int	i;
	int	s;
	int	p;
	int	c;
	int	co;

	i = 0;
	s = 0;
	p = 0;
	c = 0;
	co = 0;
	while (i < data.world.count)
	{
		printf("Object %d == ", i + 1);
		print_sp(data, i, &s, &p);
		print_co(data, i, &c, &co);
		printf("\n");
		i++;
	}
	printf("========= RENDERING STARTED =========\n");
	printf("Rendering %d objects (%d spheres, %d plane,"
		"%d cylinder, %d cone)...\n", i, s, p, c, co);
}

void	print_scene(t_data data)
{
	int	i;

	printf("========= Scene Information =========\n");
	printf("Ambient:\n");
	print_color("   Color: ", data.world.ambient);
	printf("\n");
	printf("Camera:\n");
	print_tuple("   Point: ", data.world.camera.point);
	print_tuple("   Direction: ", data.world.camera.direction);
	printf("    Fov: %.2f\n", data.world.camera.field_of_view);
	printf("\n");
	i = 0;
	while (i < data.world.light_count)
	{
		printf("Light %d:\n", i + 1);
		print_color("   Color: ", data.world.light[i].intensity);
		print_tuple("   Point: ", data.world.light[i].position);
		i++;
	}
	printf("\n");
	print_objct(data);
}
