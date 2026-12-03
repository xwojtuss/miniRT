/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   diffuse_models.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkornato <wkornato@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:27:09 by wkornato          #+#    #+#             */
/*   Updated: 2026/11/30 18:02:11 by wkornato         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"
#include "phong_reflection.h"

static double	cos_phiL_minus_phiV(t_vector normal, t_vector light_dir,
		t_vector view_vector)
{
	t_vector	l_proj;
	t_vector	v_proj;

	l_proj = add_v(scale_v(light_dir, -1),
			scale_v(normal, dot_v(light_dir, normal)));
	v_proj = add_v(view_vector, scale_v(normal, -dot_v(normal, view_vector)));
	if (get_length_v(l_proj) < SHADE_EPSILON
		|| get_length_v(v_proj) < SHADE_EPSILON)
		return (0);
	return (dot_v(normalize_v(l_proj), normalize_v(v_proj)));
}

static double	oren_nayar_fd(t_raytrace_info info, t_vector light_dir,
		t_vector view_vector)
{
	double	theta_l;
	double	theta_v;
	double	delta;
	double	a;
	double	b;

	theta_l = acos(fmin(dot_v(light_dir, info.normal_vector), 1));
	theta_v = acos(fmin(-dot_v(info.normal_vector, view_vector), 1));
	if (cos(theta_l) <= SHADE_EPSILON || cos(theta_v) <= SHADE_EPSILON)
		return (0);
	delta = sqrt(2.0 / (info.object->constants.shininess + 2.0));
	a = 1 - delta * delta / (2 * (delta * delta + 0.33));
	b = 0.45 * delta * delta / (delta * delta + 0.09);
	return (info.object->constants.diffuse * cos(theta_l) * (a + b
			* fmax(0, cos_phiL_minus_phiV(info.normal_vector, light_dir,
					view_vector)) * sin(fmax(theta_l, theta_v))
			* sin(fmin(theta_l, theta_v))));
}

double	model_fd(t_raytrace_info info, t_vector light_dir,
		t_vector view_vector)
{
	if (info.scene->light_model == OREN_NAYAR)
		return (oren_nayar_fd(info, light_dir, view_vector));
	if (info.scene->light_model == ASHIKHMIN_SHIRLEY)
		return (ashikhmin_shirley_fd(info, light_dir, view_vector));
	return (info.object->constants.diffuse * fmax(0, dot_v(light_dir,
				info.normal_vector)));
}
