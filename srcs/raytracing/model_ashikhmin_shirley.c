/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   model_ashikhmin_shirley.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkornato <wkornato@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 16:14:53 by wkornato          #+#    #+#             */
/*   Updated: 2026/11/30 18:02:11 by wkornato         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"
#include "phong_reflection.h"

static double	fresnel(double f0, double cos_theta)
{
	return (f0 + (1 - f0) * pow(1 - cos_theta, 5));
}

static double	ashikhmin_shirley_fs(t_raytrace_info info, t_vector half,
		double cos_theta_h, double max_cos_lv)
{
	double	n_u;
	double	n_v;
	double	phi;
	double	p;
	double	cos_beta;

	n_u = info.object->constants.shininess;
	n_v = n_u / ASHIKHMIN_ANISOTROPY;
	phi = atan2(dot_v(half, info.bitangent), dot_v(half, info.tangent));
	p = n_u * pow(cos(phi), 2) + n_v * pow(sin(phi), 2);
	cos_beta = -dot_v(info.normal_vector, half);
	return (sqrt((n_u + 1) * (n_v + 1))
		* fresnel(info.object->constants.specular, cos_theta_h)
		* pow(cos_beta, p)
		/ (8 * PI * cos_theta_h * max_cos_lv));
}

double	get_ashikhmin_shirley(t_raytrace_info info, t_vector light_dir,
		t_vector view_vector)
{
	double		nl;
	double		nv;
	double		vh;
	t_vector	half;

	nl = dot_v(light_dir, info.normal_vector);
	nv = -dot_v(info.normal_vector, view_vector);
	if (nl <= SHADE_EPSILON || nv <= SHADE_EPSILON)
		return (0);
	half = normalize_v(subtract_v(view_vector, light_dir));
	vh = dot_v(view_vector, half);
	return (PI * ashikhmin_shirley_fs(info, half, vh, fmax(nl, nv))
		* nl);
}

double	ashikhmin_shirley_fd(t_raytrace_info info, t_vector light_dir,
		t_vector view_vector)
{
	double	theta_l;
	double	theta_v;
	double	f_0d;
	double	f_0;
	double	brdf;

	theta_l = acos(fmin(dot_v(light_dir, info.normal_vector), 1));
	theta_v = acos(fmin(-dot_v(info.normal_vector, view_vector), 1));
	if (cos(theta_l) <= SHADE_EPSILON || cos(theta_v) <= SHADE_EPSILON)
		return (0);
	f_0d = info.object->constants.diffuse;
	f_0 = info.object->constants.specular;
	brdf = 28 * f_0d / (23 * PI) * (1 - f_0)
		* (1 - pow(1 - cos(theta_l / 2), 5))
		* (1 - pow(1 - cos(theta_v / 2), 5));
	return (PI * brdf * cos(theta_l));
}
