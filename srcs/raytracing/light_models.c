/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light_models.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkornato <wkornato@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 15:08:44 by wkornato          #+#    #+#             */
/*   Updated: 2026/11/27 19:52:16 by wkornato         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"
#include "phong_reflection.h"

static double	phong_fs(t_raytrace_info info, t_vector view_vector,
		t_vector reflected_ray)
{
	double	cos_alpha;

	cos_alpha = dot_v(reflected_ray, view_vector);
	return (info.object->constants.specular * pow(fmax(0, cos_alpha),
			info.object->constants.shininess));
}

static double	blinn_phong_fs(t_raytrace_info info, t_vector light_dir,
		t_vector view_vector)
{
	t_vector	half;
	double		cos_beta;

	half = normalize_v(subtract_v(view_vector, light_dir));
	cos_beta = -dot_v(info.normal_vector, half);
	return (info.object->constants.specular * pow(fmax(0, cos_beta),
			BLINN_EXPONENT_SCALE * info.object->constants.shininess));
}

static double	ward_fs(t_raytrace_info info, double beta, double phi,
		double cos_l_cos_v)
{
	double	m_x;
	double	m_y;

	m_x = sqrt(2.0 / (info.object->constants.shininess + 2.0));
	m_y = m_x * WARD_ANISOTROPY;
	return (info.object->constants.specular
		* exp(-pow(tan(beta), 2) * (pow(cos(phi), 2) / (m_x * m_x)
				+ pow(sin(phi), 2) / (m_y * m_y)))
		/ (4 * PI * m_x * m_y * sqrt(cos_l_cos_v)));
}

static double	get_ward(t_raytrace_info info, t_vector light_dir,
		t_vector view_vector)
{
	double		cos_theta_l;
	double		cos_theta_v;
	t_vector	half;
	double		beta;
	double		phi;

	cos_theta_l = dot_v(light_dir, info.normal_vector);
	cos_theta_v = -dot_v(info.normal_vector, view_vector);
	if (cos_theta_l <= SHADE_EPSILON || cos_theta_v <= SHADE_EPSILON)
		return (0);
	half = normalize_v(subtract_v(view_vector, light_dir));
	beta = acos(fmin(-dot_v(info.normal_vector, half), 1));
	phi = atan2(dot_v(half, info.bitangent), dot_v(half, info.tangent));
	return (PI * ward_fs(info, beta, phi, cos_theta_l * cos_theta_v)
		* cos_theta_l);
}

double	model_fs(t_raytrace_info info, t_vector light_dir,
		t_vector view_vector, t_vector reflected_ray)
{
	if (info.scene->light_model == BLINN_PHONG)
		return (blinn_phong_fs(info, light_dir, view_vector));
	if (info.scene->light_model == WARD)
		return (get_ward(info, light_dir, view_vector));
	if (info.scene->light_model == COOK_TORRANCE)
		return (cook_torrance_fs(info, light_dir, view_vector));
	if (info.scene->light_model == ASHIKHMIN_SHIRLEY)
		return (get_ashikhmin_shirley(info, light_dir, view_vector));
	if (info.scene->light_model == OREN_NAYAR)
		return (0);
	return (phong_fs(info, view_vector, reflected_ray));
}
