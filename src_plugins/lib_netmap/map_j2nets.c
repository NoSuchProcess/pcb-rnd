/*
 *                            COPYRIGHT
 *
 *  pcb-rnd, interactive printed circuit board design - map junftions and 2nets
 *  Copyright (C) 2025 Tibor 'Igor2' Palinkas
 *  (Supported by NLnet NGI0 Entrust in 2025)
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 *
 *  Contact:
 *    Project page: http://repo.hu/projects/pcb-rnd
 *    lead developer: http://repo.hu/projects/pcb-rnd/contact.html
 *    mailing list: pcb-rnd (at) list.repo.hu (send "subscribe")
 */

#include <librnd/core/error.h>

#include "data.h"
#include "find.h"

#include "map_j2nets.h"


static int j2net_found_cb(pcb_find_t *ctx, pcb_any_obj_t *new_obj, pcb_any_obj_t *arrived_from, pcb_found_conn_type_t ctype)
{
	pcb_j2netmap_t *map = ctx->user_data;
	rnd_trace("j2net found: #%ld -> #%ld\n", arrived_from == NULL ? 0 : arrived_from->ID, new_obj->ID);
	return 0;
}

RND_INLINE void j2nets_find_from_obj(pcb_find_t *fctx, pcb_data_t *data, pcb_any_obj_t *from)
{
	if (PCB_DFLAG_TEST(&from->Flags, fctx->mark) != 0)
		return; /* already found */

	pcb_find_from_obj(fctx, data, from);
}

static void j2nets_find_from_all(pcb_find_t *fctx, pcb_data_t *data)
{
	pcb_pstk_t *ps;
	pcb_subc_t *subc;

	for(ps = padstacklist_first(&data->padstack); ps != NULL; ps = ps->link.next)
		j2nets_find_from_obj(fctx, data, (pcb_any_obj_t *)ps);

	TODO("search from any other types as well, per copper layer")

	/* recurse in subcircuits for copper objects */
	for(subc = pcb_subclist_first(&data->subc); subc != NULL; subc = subc->link.next)
		j2nets_find_from_all(fctx, subc->data);
}

int pcb_map_j2nets_init(pcb_j2netmap_t *map, pcb_board_t *pcb)
{
	pcb_find_t fctx = {0};

	map->pcb = pcb;

	fctx.found_cb = j2net_found_cb;
	fctx.user_data = map;

	j2nets_find_from_all(&fctx, pcb->Data);
	pcb_find_free(&fctx);
	return 0;
}


int pcb_map_j2nets_uninit(pcb_j2netmap_t *map)
{
	return 0;
}

