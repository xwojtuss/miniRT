/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   model_cook_torrance.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkornato <wkornato@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 17:42:36 by wkornato          #+#    #+#             */
/*   Updated: 2026/11/27 19:52:16 by wkornato         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"
#include "phong_reflection.h"

static double	get_beckmann(double cos_beta, double shininess)
{
	double	m_b;
	double	beta;

	m_b = sqrt(2.0 / (shininess + 2.0));
	beta = acos(fmin(cos_beta, 1));
	return (1 / (4 * m_b * pow(cos(beta), 4))
		* exp(-pow(tan(beta), 2) / (m_b * m_b)));
}

static double	fresnel(double f0, double cos_theta)
{
	return (f0 + (1 - f0) * pow(1 - cos_theta, 5));
}

double	cook_torrance_fs(t_raytrace_info info, t_vector light_dir,
		t_vector view_vector)
{
	double	nl;
	double	nv;
	double	nh;
	double	vh;
	double	brdf;

	nl = dot_v(light_dir, info.normal_vector);
	nv = -dot_v(info.normal_vector, view_vector);
	nh = -dot_v(info.normal_vector,
			normalize_v(subtract_v(view_vector, light_dir)));
	vh = dot_v(view_vector, normalize_v(subtract_v(view_vector, light_dir)));

	if (nl <= SHADE_EPSILON || nv <= SHADE_EPSILON
		|| nh <= SHADE_EPSILON || vh <= SHADE_EPSILON)
		return (0);

	brdf = fresnel(info.object->constants.specular, vh)
		* fmin(1, fmin(2 * nh * nv / vh, 2 * nh * nl / vh))
		* get_beckmann(nh, info.object->constants.shininess)
		/ (PI * nv * nl);
	return (PI * brdf * nl);
}
