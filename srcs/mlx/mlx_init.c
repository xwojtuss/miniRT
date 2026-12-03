/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkornato <wkornato@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/24 15:40:26 by wkornato          #+#    #+#             */
/*   Updated: 2024/12/31 21:12:24 by wkornato         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_rt.h"

static bool	open_texture_helper(t_texture *texture, t_scene *scene)
{
	if (texture)
	{
		texture->img.img = mlx_xpm_file_to_image(scene->mlx, texture->name,
				&texture->width, &texture->height);
		if (!texture->img.img)
			err_free("Could not open texture", scene);
		texture->img.addr = mlx_get_data_addr(texture->img.img,
				&texture->img.bits_per_pixel, &texture->img.line_length,
				&texture->img.endian);
		if (!texture->img.addr)
			err_free("Could not get texture address", scene);
		if (texture->width <= 0 || texture->height <= 0)
			err_free("Texture is not correct", scene);
	}
	return (true);
}

void	open_textures(t_scene *scene)
{
	t_objects	*curr;

	curr = scene->objects;
	while (curr)
	{
		open_texture_helper(curr->texture, scene);
		open_texture_helper(curr->bump, scene);
		curr = curr->next;
	}
}

static char	*get_window_title(int light_model)
{
	if (light_model == BLINN_PHONG)
		return ("miniRT blinn-phong");
	if (light_model == WARD)
		return ("miniRT ward");
	if (light_model == COOK_TORRANCE)
		return ("miniRT cook-torrance");
	if (light_model == OREN_NAYAR)
		return ("miniRT oren-nayar");
	if (light_model == ASHIKHMIN_SHIRLEY)
		return ("miniRT ashikhmin-shirley");
	return ("miniRT phong");
}

void	initialize_mlx(t_scene *scene)
{
	scene->mlx = mlx_init();
	if (!scene->mlx)
		err_free("Could not initialize mlx", scene);
	scene->win = mlx_new_window(scene->mlx, scene->win_width, scene->win_height,
			get_window_title(scene->light_model));
	if (!scene->win)
		err_free("Could not create window", scene);
	scene->img.img = mlx_new_image(scene->mlx, scene->win_width,
			scene->win_height);
	if (!scene->img.img)
		err_free("Could not create image", scene);
	scene->img.addr = mlx_get_data_addr(scene->img.img,
			&scene->img.bits_per_pixel, &scene->img.line_length,
			&scene->img.endian);
	if (!scene->img.addr)
		err_free("Could not get image address", scene);
	open_textures(scene);
	mlx_hook(scene->win, DestroyNotify, NoEventMask, close_win_handler, scene);
	mlx_hook(scene->win, KeyPress, KeyPressMask, key_hook, scene);
	if (DEBUG_TOOLS)
		mlx_mouse_hook(scene->win, (int (*)(int, int, int, void *))mouse_click_handler, scene);
}
