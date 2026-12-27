/* Gengis - Callbacks
 * callbacks.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <dirent.h>
#include "main.h"
#include "callbacks.h"
#include "gtk3_drawing.h"

/* Prototypes de fonctions internes */
void dfs_interconnection(int node, int *visited, int adjacency[MAX_POINTS][MAX_POINTS],
                         int *component, int *comp_size, int num_points);

/* ===== GESTION DES FICHIERS DISPONIBLES ===== */

#define MAX_FILE_MENU_ITEMS 20
static char available_files[MAX_FILE_MENU_ITEMS][256];
static int num_available_files = 0;

/* Callbacks pour charger des files spécifiques depuis le menu */
void load_file_0(Widget w, void *data) { if (num_available_files > 0) load_specific_file(available_files[0], (MyProgram*)data); }
void load_file_1(Widget w, void *data) { if (num_available_files > 1) load_specific_file(available_files[1], (MyProgram*)data); }
void load_file_2(Widget w, void *data) { if (num_available_files > 2) load_specific_file(available_files[2], (MyProgram*)data); }
void load_file_3(Widget w, void *data) { if (num_available_files > 3) load_specific_file(available_files[3], (MyProgram*)data); }
void load_file_4(Widget w, void *data) { if (num_available_files > 4) load_specific_file(available_files[4], (MyProgram*)data); }
void load_file_5(Widget w, void *data) { if (num_available_files > 5) load_specific_file(available_files[5], (MyProgram*)data); }
void load_file_6(Widget w, void *data) { if (num_available_files > 6) load_specific_file(available_files[6], (MyProgram*)data); }
void load_file_7(Widget w, void *data) { if (num_available_files > 7) load_specific_file(available_files[7], (MyProgram*)data); }
void load_file_8(Widget w, void *data) { if (num_available_files > 8) load_specific_file(available_files[8], (MyProgram*)data); }
void load_file_9(Widget w, void *data) { if (num_available_files > 9) load_specific_file(available_files[9], (MyProgram*)data); }
void load_file_10(Widget w, void *data) { if (num_available_files > 10) load_specific_file(available_files[10], (MyProgram*)data); }
void load_file_11(Widget w, void *data) { if (num_available_files > 11) load_specific_file(available_files[11], (MyProgram*)data); }
void load_file_12(Widget w, void *data) { if (num_available_files > 12) load_specific_file(available_files[12], (MyProgram*)data); }
void load_file_13(Widget w, void *data) { if (num_available_files > 13) load_specific_file(available_files[13], (MyProgram*)data); }
void load_file_14(Widget w, void *data) { if (num_available_files > 14) load_specific_file(available_files[14], (MyProgram*)data); }
void load_file_15(Widget w, void *data) { if (num_available_files > 15) load_specific_file(available_files[15], (MyProgram*)data); }
void load_file_16(Widget w, void *data) { if (num_available_files > 16) load_specific_file(available_files[16], (MyProgram*)data); }
void load_file_17(Widget w, void *data) { if (num_available_files > 17) load_specific_file(available_files[17], (MyProgram*)data); }
void load_file_18(Widget w, void *data) { if (num_available_files > 18) load_specific_file(available_files[18], (MyProgram*)data); }
void load_file_19(Widget w, void *data) { if (num_available_files > 19) load_specific_file(available_files[19], (MyProgram*)data); }

/* NOTE: file_callbacks n'est plus utilisé avec GTK 3 - commenté pour éviter warning */
/*
typedef void (*FileLoadCallback)(Widget, void*);
static FileLoadCallback file_callbacks[MAX_FILE_MENU_ITEMS] = {
    load_file_0, load_file_1, load_file_2, load_file_3, load_file_4,
    load_file_5, load_file_6, load_file_7, load_file_8, load_file_9,
    load_file_10, load_file_11, load_file_12, load_file_13, load_file_14,
    load_file_15, load_file_16, load_file_17, load_file_18, load_file_19
};
*/

/* Fonction pour créer le menu de chargement de files */
/* NOTE: Cette fonction n'est plus utilisée avec GTK 3 */
/* Le menu est maintenant créé dans gtk3_main.c */
int create_file_load_menu(Widget parent_menu, MyProgram *me)
{
    /* Stub pour compatibilité - ne fait rien avec GTK 3 */
    /* La création du menu de chargement est gérée dans gtk3_main.c */
    return 0;
}

/* ===== CALLBACKS POUR LES BOUTONS DE MENU ===== */

void mode_panel(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_PANEL;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Creating panels\n");
    printf("Click to add vertices. Double-click to close panel.\n");
}

void mode_create_point(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_CREATE_POINT;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Create point - click inside a panel near its edge\n");
}

void mode_create_point_on_cable(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_CREATE_POINT_ON_CABLE;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Create point on cable - click near a cable\n");
}

void mode_delete_panel(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_DELETE_PANEL;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Delete panel - click near its barycentre\n");
}

void mode_delete_point(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_DELETE_POINT;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Delete point - click inside a panel near its node\n");
}

void mode_delete_cable(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_DELETE_CABLE;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Delete cable - click near its barycentre\n");
}

void mode_delete_link(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_DELETE_LINK;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Delete link - click near its barycentre\n");
}

void mode_move_panel(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_MOVE_PANEL;
    me->current_poly = -1;
    me->temp_point = -1;
    me->moving_panel = -1;
    me->is_moving_panel = FALSE;
    me->moving_cable = -1;
    me->is_moving_cable = FALSE;
    me->moving_point = -1;
    me->is_moving_point = FALSE;
    me->is_panning = FALSE;
    printf("Mode: Move panel - click its barycentre and drag with left mouse button\n");
}

void mode_move_cable(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_MOVE_CABLE;
    me->current_poly = -1;
    me->temp_point = -1;
    me->moving_panel = -1;
    me->is_moving_panel = FALSE;
    me->moving_cable = -1;
    me->is_moving_cable = FALSE;
    me->moving_point = -1;
    me->is_moving_point = FALSE;
    me->is_panning = FALSE;
    printf("Mode: Move cable - click near its barycentre and drag with left mouse button\n");
}

void mode_move_point(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_MOVE_POINT;
    me->current_poly = -1;
    me->temp_point = -1;
    me->moving_panel = -1;
    me->is_moving_panel = FALSE;
    me->moving_cable = -1;
    me->is_moving_cable = FALSE;
    me->moving_point = -1;
    me->is_moving_point = FALSE;
    me->is_panning = FALSE;
    printf("Mode: Move point - click near a point and drag with left mouse button\n");
}

void mode_cable(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_CABLE;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Creating cables\n");
    printf("Click on two points (existing or new) to create a cable.\n");
}

void mode_link(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_LINK;
    me->current_poly = -1;
    me->temp_point = -1;
    printf("Mode: Creating links\n");
    printf("Click on two existing points to create a link.\n");
}

void clear_all(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    int i;

    /* Sauvegarder l'état pour undo */
    save_state(me);

    me->num_points = 0;
    me->num_panels = 0;
    me->num_cables = 0;
    me->num_links = 0;
    me->current_poly = -1;
    me->temp_point = -1;

    for (i = 0; i < MAX_POINTS; i++) {
        me->points[i].used = FALSE;
    }

    printf("All cleared\n");
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void quit_program(Widget w, void *data)
{
    printf("Goodbye!\n");
    exit(0);
}

void set_view_plane(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *plane_str;
    int plane_value;

    plane_str = GetString("Choose view plane:\n1: Normal=X (window axes: Y,Z)\n2: Normal=Y (window axes: Z,X)\n3: Normal=Z (window axes: X,Y)", "3");

    if (!plane_str) {
        printf("Cancelled\n");
        return;
    }

    plane_value = atoi(plane_str);

    if (plane_value < 1 || plane_value > 3) {
        printf("Invalid value. Please enter 1, 2 or 3.\n");
        free(plane_str);
        return;
    }

    me->view_plane = plane_value;

    switch (plane_value) {
        case 1:
            printf("View plane set: Normal=X (window axes: Y,Z)\n");
            break;
        case 2:
            printf("View plane set: Normal=Y (window axes: Z,X)\n");
            break;
        case 3:
            printf("View plane set: Normal=Z (window axes: X,Y)\n");
            break;
    }

    free(plane_str);

    /* Redessiner */
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

/* ===== CALLBACKS POUR LES ÉVÉNEMENTS SOURIS ===== */

/* Find the nearest edge of a closed panel in screen coordinates. */
static int find_panel_edge_for_click(MyProgram *me, int x, int y,
                                     int *panel_idx_out, int *edge_idx_out,
                                     double *edge_t_out, int inside_required)
{
    int i, j;
    double closest_dist2 = 0.0, closest_t = 0.0;
    int closest_panel = -1, closest_edge = -1;

    for (i = 0; i < me->num_panels; i++) {
        Panel *panel = &me->panels[i];
        int inside = FALSE;
        int valid = TRUE;
        double best_dist2 = 0.0, best_t = 0.0;
        int best_edge = -1;

        if (!panel->closed || panel->num_points < 3) continue;
        for (j = 0; j < panel->num_points; j++) {
            int idx = panel->points[j];
            if (idx < 0 || idx >= me->num_points || !me->points[idx].used) {
                valid = FALSE;
                break;
            }
        }
        if (!valid) continue;

        /* Ray casting tests whether the click lies within the panel. */
        {
            int k;
            for (j = 0, k = panel->num_points - 1;
                 j < panel->num_points; k = j++) {
                int jx, jy, kx, ky;
                Point *pj = &me->points[panel->points[j]];
                Point *pk = &me->points[panel->points[k]];
                world_to_screen(me, pj->x, pj->y, pj->z, &jx, &jy);
                world_to_screen(me, pk->x, pk->y, pk->z, &kx, &ky);
                if (((jy > y) != (ky > y)) &&
                    (x < (double)(kx - jx) * (y - jy) /
                         (double)(ky - jy) + jx))
                    inside = !inside;
            }
        }
        if (inside_required && !inside) continue;

        for (j = 0; j < panel->num_points; j++) {
            int next = (j + 1) % panel->num_points;
            int ax, ay, bx, by;
            double dx, dy, len2, t, px, py, ex, ey, dist2;
            Point *a = &me->points[panel->points[j]];
            Point *b = &me->points[panel->points[next]];
            world_to_screen(me, a->x, a->y, a->z, &ax, &ay);
            world_to_screen(me, b->x, b->y, b->z, &bx, &by);
            dx = bx - ax;
            dy = by - ay;
            len2 = dx * dx + dy * dy;
            if (len2 <= 0.0) continue;
            t = ((x - ax) * dx + (y - ay) * dy) / len2;
            if (t < 0.0) t = 0.0;
            if (t > 1.0) t = 1.0;
            px = ax + t * dx;
            py = ay + t * dy;
            ex = x - px;
            ey = y - py;
            dist2 = ex * ex + ey * ey;
            if (best_edge < 0 || dist2 < best_dist2) {
                best_dist2 = dist2;
                best_edge = j;
                best_t = t;
            }
        }
        if (best_edge >= 0 &&
            (closest_edge < 0 || best_dist2 < closest_dist2)) {
            closest_dist2 = best_dist2;
            closest_t = best_t;
            closest_panel = i;
            closest_edge = best_edge;
        }
    }
    if (closest_edge >= 0) {
        *panel_idx_out = closest_panel;
        *edge_idx_out = closest_edge;
        *edge_t_out = closest_t;
        return TRUE;
    }
    return FALSE;
}

void button_down(Widget w, int button, int x, int y, void *data)
{
    MyProgram *me = (MyProgram *)data;
    int point_idx;

    /* Gérer le zoom avec la molette */
    if (button == 4) {  /* Molette vers le haut = Zoom In */
        zoom_at_center(me, me->zoom_factor * 1.1);
        printf("Zoom: %.2fx\n", me->zoom_factor);
                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
        return;
    }
    if (button == 5) {  /* Molette vers le bas = Zoom Out */
        zoom_at_center(me, me->zoom_factor / 1.1);
        printf("Zoom: %.2fx\n", me->zoom_factor);
                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
        return;
    }

    /* Le bouton droit reste réservé au panning de la vue. */
    if (button == 3) {
        me->is_panning = TRUE;
        me->last_mouse_x = x;
        me->last_mouse_y = y;
        printf("Pan mode enabled\n");
        return;
    }

    /* Bouton gauche (button == 1) pour les opérations normales */
    if (button != 1) return;

    switch (me->current_mode) {

    case MODE_MODIFY_UV:
        /* Détecter le côté de panele cliqué */
        {
            int panel_idx = -1, candidate_edge = -1;
            int poly_idx = -1, edge_idx = -1;
            double t;

            /* Le clic doit être dans le panneau ; le helper renvoie alors
             * son côté le plus proche sans limite de distance. */
            if (find_panel_edge_for_click(me, x, y, &panel_idx,
                                          &candidate_edge, &t, TRUE)) {
                poly_idx = panel_idx;
                edge_idx = candidate_edge;
            }

            if ((poly_idx != -1) && (edge_idx != -1)) {
                /* Stocker le côté sélectionné et mettre en évidence */
                me->selected_poly = poly_idx;
                me->selected_edge = edge_idx;

                /* Redessiner pour mettre en évidence */
                                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */

                /* Afficher la boîte de dialogue pour modifier u,v */
                int p1_idx = me->panels[poly_idx].points[edge_idx];
                int p2_idx = me->panels[poly_idx].points[(edge_idx+1) % me->panels[poly_idx].num_points];

                char prompt[512];
                char *values_str;
                double u1, v1, u2, v2, lu, lv;

                u1 = me->points[p1_idx].u;
                v1 = me->points[p1_idx].v;
                u2 = me->points[p2_idx].u;
                v2 = me->points[p2_idx].v;
                lu = u2 - u1;
                lv = v2 - v1;

                sprintf(prompt, "Edge of panel %d (points %d-%d)\n"
                               "u1=%.1f		v1=%.1f\n"
                               "u2=%.1f		v2=%.1f\n"
                               "lu=%.1f		lv=%.1f\n\n"
                               "Format: u1 v1 lu lv",
                        poly_idx+1, p1_idx+1, p2_idx+1, u1, v1, u2, v2, lu, lv);

                char default_val[128];
                sprintf(default_val, "%.1f		%.1f		%.1f		%.1f", u1, v1, lu, lv);

                values_str = GetString(prompt, default_val);
                if (values_str) {
                    double new_u1, new_v1, new_lu, new_lv;
                    if (sscanf(values_str, "%lf %lf %lf %lf", &new_u1, &new_v1, &new_lu, &new_lv) == 4) {
                        /* Calculer automatiquement u2 et v2 */
                        double new_u2 = new_u1 + new_lu;
                        double new_v2 = new_v1 + new_lv;

                        /* Sauvegarder pour undo */
                        save_state(me);

                        me->points[p1_idx].u = new_u1;
                        me->points[p1_idx].v = new_v1;
                        me->points[p2_idx].u = new_u2;
                        me->points[p2_idx].v = new_v2;

                        printf("UV modified: P%d(%.2f,%.2f) P%d(%.2f,%.2f) lu=%.2f lv=%.2f\n",
                               p1_idx+1, new_u1, new_v1, p2_idx+1, new_u2, new_v2, new_lu, new_lv);
                    } else {
                        printf("Invalid format\n");
                    }
                    free(values_str);
                }

                /* Désélectionner le côté */
                me->selected_poly = -1;
                me->selected_edge = -1;

                /* Redessiner */
                                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
            } else {
                printf("No edge found near click\n");
            }
        }
        break;


    case MODE_MODIFY_PANEL:
        {
            int poly_idx = -1, edge_idx = -1;
            int candidate_panel, candidate_edge;
            double t;

            /* Le clic intérieur choisit le côté le plus proche du panneau. */
            if (find_panel_edge_for_click(me, x, y, &candidate_panel,
                                          &candidate_edge, &t, TRUE)) {
                poly_idx = candidate_panel;
                edge_idx = candidate_edge;
            }

            if ((poly_idx != -1) && (edge_idx != -1)) {
                /* Stocker le côté sélectionné et mettre en évidence */
                me->selected_poly = poly_idx;
                me->selected_edge = edge_idx;

                /* Redessiner pour mettre en évidence */
                                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */

                /* Afficher la boîte de dialogue pour modifier u,v */
                int p1_idx = me->panels[poly_idx].points[edge_idx];
                //int p2_idx = me->panels[poly_idx].points[(edge_idx+1) % me->panels[poly_idx].num_points];

                char prompt[512];
                char *values_str;
		double T_stiffness;
		double C_stiffness;
		double MOS;
		double length;
		//double vol_mass;
		//double diameter;
		//double knot_size;
		//double cd;
		//double f;
		//double meshing_step;
		//int meshing_type;
		
                T_stiffness 	= me->panels[poly_idx].T_stiffness;
                C_stiffness 	= me->panels[poly_idx].C_stiffness;
                MOS		= me->panels[poly_idx].MOS;
                length		= me->panels[poly_idx].length;
                //vol_mass	= me->panels[poly_idx].vol_mass;
                //diameter	= me->panels[poly_idx].diameter;
                //knot_size	= me->panels[poly_idx].knot_size;
                //cd		= me->panels[poly_idx].cd;
                //f		= me->panels[poly_idx].f;
                //meshing_step	= me->panels[poly_idx].meshing_step;
                //meshing_type	= me->panels[poly_idx].meshing_type;
 
                sprintf(prompt, "panel %d \n"
                               "Traction stiffness=%.0f\n"
                               "Compression stiffness=%.0f\n"
                               "Mesh opening Stiffness=%.3f\n"
                               "Size length=%.3f",
                        poly_idx+1, T_stiffness, C_stiffness, MOS, length);

                char default_val[128];
                sprintf(default_val, "%.0f %.0f %.3f %.3f", T_stiffness, C_stiffness, MOS, length);

                values_str = GetString(prompt, default_val);
                if (values_str) {
                    double new_T_stiffness, new_C_stiffness, new_MOS, new_length;
                    if (sscanf(values_str, "%lf %lf %lf %lf", &new_T_stiffness, &new_C_stiffness, &new_MOS, &new_length) == 4) {

                        /* Sauvegarder pour undo */
                        save_state(me);

                        me->panels[poly_idx].T_stiffness = new_T_stiffness;
                        me->panels[poly_idx].C_stiffness = new_C_stiffness;
                        me->panels[poly_idx].MOS = new_MOS;
                        me->panels[poly_idx].length = new_length;

                        printf("Panel modified: P%d  T_stiffness=%.0f C_stiffness=%.0f  MOS=%.3f length=%.3f\n",
                               p1_idx+1, new_T_stiffness, new_C_stiffness, new_MOS, new_length);
                    } else {
                        printf("Invalid format\n");
                    }
                    free(values_str);
                }

                /* Désélectionner le côté */
                me->selected_poly = -1;
                me->selected_edge = -1;

                /* Redessiner */
                                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
            } else {
                printf("No edge found near click\n");
            }
        }
        break;


    case MODE_MODIFY_Z:
        /* Trouver le point cliqué et modifier sa coordonnée Z */
        {
            int point_idx = find_point(me, x, y, 10);
            if (point_idx != -1) {
                char prompt[256];
                char default_val[64];
                char *value_str;

                sprintf(prompt, "Modify Z coordinate of point %d\n"
                               "Current: x=%d y=%d z=%d\n\n"
                               "Enter new Z value:",
                        point_idx+1,
                        me->points[point_idx].x,
                        me->points[point_idx].y,
                        me->points[point_idx].z);

                sprintf(default_val, "%d", me->points[point_idx].z);

                value_str = GetString(prompt, default_val);
                if (value_str) {
                    int new_z;
                    if (sscanf(value_str, "%d", &new_z) == 1) {
                        /* Sauvegarder pour undo */
                        save_state(me);

                        me->points[point_idx].z = new_z;

                        printf("Z modified: Point %d: z=%d\n", point_idx+1, new_z);

                        /* Redessiner */
                                                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
                    } else {
                        printf("Invalid format\n");
                    }
                    free(value_str);
                }
            } else {
                printf("No point found near click\n");
            }
        }
        break;

    case MODE_ALIGN:
        /* Commencer la sélection rectangulaire */
        {
            me->selecting = TRUE;
            screen_to_world(me, x, y, &me->select_x1, &me->select_y1, &me->select_z1);
            me->select_x2 = me->select_x1;
            me->select_y2 = me->select_y1;
            me->select_z2 = me->select_z1;
            printf("Rectangle selection started\n");
        }
        break;

    case MODE_MOVE_PANEL:
        {
            int i, j;
            int nearest_panel = -1;
            double best_dist2 = 0.0;

            me->moving_panel = -1;
            for (i = 0; i < me->num_panels; i++) {
                double cx = 0.0, cy = 0.0, cz = 0.0;
                double dx, dy, dist2;
                int center_x, center_y, count = 0;
                for (j = 0; j < me->panels[i].num_points; j++) {
                    int point_idx = me->panels[i].points[j];
                    if (point_idx < 0 || point_idx >= me->num_points ||
                        !me->points[point_idx].used)
                        continue;
                    cx += me->points[point_idx].x;
                    cy += me->points[point_idx].y;
                    cz += me->points[point_idx].z;
                    count++;
                }
                if (count == 0) continue;
                cx /= count;
                cy /= count;
                cz /= count;
                world_to_screen(me, (int)cx, (int)cy, (int)cz,
                                &center_x, &center_y);
                dx = x - center_x;
                dy = y - center_y;
                dist2 = dx * dx + dy * dy;
                if (nearest_panel == -1 || dist2 < best_dist2) {
                    best_dist2 = dist2;
                    nearest_panel = i;
                }
            }
            if (nearest_panel >= 0) {
                me->moving_panel = nearest_panel;
                save_state(me);
                me->is_moving_panel = TRUE;
                me->last_mouse_x = x;
                me->last_mouse_y = y;
                me->is_panning = FALSE;
                printf("Panel %d selected; drag with left mouse button\n", nearest_panel + 1);
            } else {
                printf("No panel available to move\n");
            }
        }
        break;

    case MODE_MOVE_CABLE:
        {
            int i;
            int nearest_cable = -1;
            double best_dist2 = 0.0;

            me->moving_cable = -1;
            for (i = 0; i < me->num_cables; i++) {
                int p1 = me->cables[i].p1;
                int p2 = me->cables[i].p2;
                int center_x, center_y;
                double dx, dy, dist2;
                if (p1 < 0 || p1 >= me->num_points || p2 < 0 || p2 >= me->num_points ||
                    !me->points[p1].used || !me->points[p2].used)
                    continue;
                world_to_screen(me,
                    (me->points[p1].x + me->points[p2].x) / 2,
                    (me->points[p1].y + me->points[p2].y) / 2,
                    (me->points[p1].z + me->points[p2].z) / 2,
                    &center_x, &center_y);
                dx = x - center_x;
                dy = y - center_y;
                dist2 = dx * dx + dy * dy;
                if (nearest_cable == -1 || dist2 < best_dist2) {
                    best_dist2 = dist2;
                    nearest_cable = i;
                }
            }
            if (nearest_cable >= 0) {
                me->moving_cable = nearest_cable;
                save_state(me);
                me->is_moving_cable = TRUE;
                me->last_mouse_x = x;
                me->last_mouse_y = y;
                me->is_panning = FALSE;
                printf("Cable %d selected; drag with left mouse button\n", nearest_cable + 1);
            } else {
                printf("No cable available to move\n");
            }
        }
        break;

    case MODE_MOVE_POINT:
        {
            int i;
            int nearest_point = -1;
            double best_dist2 = 0.0;

            me->moving_point = -1;
            for (i = 0; i < me->num_points; i++) {
                int sx, sy;
                double dx, dy, dist2;
                if (!me->points[i].used) continue;
                world_to_screen(me, me->points[i].x, me->points[i].y,
                                me->points[i].z, &sx, &sy);
                dx = x - sx;
                dy = y - sy;
                dist2 = dx * dx + dy * dy;
                if (nearest_point == -1 || dist2 < best_dist2) {
                    best_dist2 = dist2;
                    nearest_point = i;
                }
            }
            if (nearest_point >= 0) {
                me->moving_point = nearest_point;
                save_state(me);
                me->is_moving_point = TRUE;
                me->last_mouse_x = x;
                me->last_mouse_y = y;
                me->is_panning = FALSE;
                printf("Point %d selected; drag with left mouse button\n", nearest_point + 1);
            } else {
                printf("No point available to move\n");
            }
        }
        break;

    case MODE_DELETE_POINT:
        {
            int i, j;
            int panel_idx = -1;
            int point_slot = -1;
            double best_dist2 = 0.0;

            /* A panel qualifies only when the click lies inside its projected polygon. */
            for (i = 0; i < me->num_panels; i++) {
                Panel *panel = &me->panels[i];
                int inside = FALSE;
                int valid = TRUE;

                if (panel->num_points < 3) continue;
                for (j = 0; j < panel->num_points; j++) {
                    int idx = panel->points[j];
                    if (idx < 0 || idx >= me->num_points || !me->points[idx].used) {
                        valid = FALSE;
                        break;
                    }
                }
                if (!valid) continue;

                /* Ray casting in screen coordinates determines panel containment. */
                {
                    int inside_poly = FALSE;
                    int k;
                    for (j = 0, k = panel->num_points - 1;
                         j < panel->num_points; k = j++) {
                        int jx, jy, kx, ky;
                        Point *pj = &me->points[panel->points[j]];
                        Point *pk = &me->points[panel->points[k]];
                        world_to_screen(me, pj->x, pj->y, pj->z, &jx, &jy);
                        world_to_screen(me, pk->x, pk->y, pk->z, &kx, &ky);
                        if (((jy > y) != (ky > y)) &&
                            (x < (double)(kx - jx) * (y - jy) /
                                 (double)(ky - jy) + jx))
                            inside_poly = !inside_poly;
                    }
                    inside = inside_poly;
                }
                if (!inside) continue;

                for (j = 0; j < panel->num_points; j++) {
                    int idx = panel->points[j];
                    int sx, sy;
                    double dx, dy, dist2;
                    world_to_screen(me, me->points[idx].x, me->points[idx].y,
                                    me->points[idx].z, &sx, &sy);
                    dx = x - sx;
                    dy = y - sy;
                    dist2 = dx * dx + dy * dy;
                    if (panel_idx == -1 || dist2 < best_dist2) {
                        best_dist2 = dist2;
                        panel_idx = i;
                        point_slot = j;
                    }
                }
            }

            if (panel_idx < 0 || point_slot < 0) {
                printf("Click inside a panel to delete its nearest point\n");
                break;
            }
            if (me->panels[panel_idx].num_points <= 3) {
                printf("Cannot delete a point: a panel must keep at least 3 points\n");
                break;
            }

            save_state(me);
            {
                Panel *panel = &me->panels[panel_idx];
                int old_count = panel->num_points;
                int removed_point = panel->points[point_slot];
                int closing_edge_type = panel->edge_types[old_count - 1];

                for (i = 0; i < me->num_links; ) {
                    if (me->links[i].p1 == removed_point ||
                        me->links[i].p2 == removed_point) {
                        memmove(&me->links[i], &me->links[i + 1],
                                (me->num_links - i - 1) * sizeof(Link));
                        me->num_links--;
                    } else {
                        i++;
                    }
                }

                for (j = point_slot; j < old_count - 1; j++)
                    panel->points[j] = panel->points[j + 1];
                /* Edge types describe outgoing edges; preserve the incoming edge
                   at the removed vertex and shift the following edge types. */
                for (j = point_slot; j < old_count - 1; j++)
                    panel->edge_types[j] = panel->edge_types[j + 1];
                panel->num_points--;
                if (panel->closed && point_slot < old_count - 1)
                    panel->edge_types[panel->num_points - 1] = closing_edge_type;

                /* Hide the global point only when no remaining geometry uses it. */
                {
                    int still_referenced = FALSE;
                    for (i = 0; i < me->num_panels && !still_referenced; i++) {
                        for (j = 0; j < me->panels[i].num_points; j++) {
                            if (me->panels[i].points[j] == removed_point) {
                                still_referenced = TRUE;
                                break;
                            }
                        }
                    }
                    for (i = 0; i < me->num_cables && !still_referenced; i++) {
                        if (me->cables[i].p1 == removed_point ||
                            me->cables[i].p2 == removed_point)
                            still_referenced = TRUE;
                    }
                    if (!still_referenced)
                        me->points[removed_point].used = FALSE;
                }
                printf("Point %d removed from panel %d\n", removed_point + 1,
                       panel_idx + 1);
            }
        }
        break;

    case MODE_DELETE_PANEL:
        {
            int i, j;
            int panel_idx = -1;
            double best_dist2 = 0.0;
            unsigned char removed_point[MAX_POINTS] = {0};
            for (i = 0; i < me->num_panels; i++) {
                double cx = 0.0, cy = 0.0, cz = 0.0;
                double dx, dy, dist2;
                int center_x, center_y;
                int count = 0;
                for (j = 0; j < me->panels[i].num_points; j++) {
                    int idx = me->panels[i].points[j];
                    if (idx < 0 || idx >= me->num_points || !me->points[idx].used) continue;
                    cx += me->points[idx].x;
                    cy += me->points[idx].y;
                    cz += me->points[idx].z;
                    count++;
                }
                if (count == 0) continue;
                cx /= count;
                cy /= count;
                cz /= count;
                world_to_screen(me, (int)cx, (int)cy, (int)cz,
                                &center_x, &center_y);
                dx = x - center_x;
                dy = y - center_y;
                dist2 = dx * dx + dy * dy;
                if (panel_idx == -1 || dist2 < best_dist2) {
                    best_dist2 = dist2;
                    panel_idx = i;
                }
            }

            if (panel_idx == -1) {
                printf("No panel barycentre found near click\n");
                break;
            }

            save_state(me);
            for (j = 0; j < me->panels[panel_idx].num_points; j++) {
                int idx = me->panels[panel_idx].points[j];
                if (idx >= 0 && idx < me->num_points) removed_point[idx] = 1;
            }
            for (i = 0; i < me->num_panels; i++) {
                if (i == panel_idx) continue;
                for (j = 0; j < me->panels[i].num_points; j++) {
                    int idx = me->panels[i].points[j];
                    if (idx >= 0 && idx < me->num_points) removed_point[idx] = 0;
                }
            }

            for (i = 0; i < me->num_links; ) {
                if ((me->links[i].p1 >= 0 && me->links[i].p1 < me->num_points && removed_point[me->links[i].p1]) ||
                    (me->links[i].p2 >= 0 && me->links[i].p2 < me->num_points && removed_point[me->links[i].p2])) {
                    memmove(&me->links[i], &me->links[i + 1], (me->num_links - i - 1) * sizeof(Link));
                    me->num_links--;
                } else i++;
            }

            for (i = 0; i < me->num_cables; ) {
                if ((me->cables[i].p1 >= 0 && me->cables[i].p1 < me->num_points && removed_point[me->cables[i].p1]) ||
                    (me->cables[i].p2 >= 0 && me->cables[i].p2 < me->num_points && removed_point[me->cables[i].p2])) {
                    memmove(&me->cables[i], &me->cables[i + 1], (me->num_cables - i - 1) * sizeof(Cable));
                    me->num_cables--;
                } else i++;
            }

            memmove(&me->panels[panel_idx], &me->panels[panel_idx + 1],
                    (me->num_panels - panel_idx - 1) * sizeof(Panel));
            me->num_panels--;

            {
                int old_num_points = me->num_points;
                int new_num_points = 0;
                int point_map[MAX_POINTS];
                for (i = 0; i < old_num_points; i++) {
                    if (removed_point[i] || !me->points[i].used) {
                        point_map[i] = -1;
                    } else {
                        point_map[i] = new_num_points;
                        if (new_num_points != i) me->points[new_num_points] = me->points[i];
                        new_num_points++;
                    }
                }
                for (i = 0; i < me->num_panels; i++)
                    for (j = 0; j < me->panels[i].num_points; j++)
                        me->panels[i].points[j] = point_map[me->panels[i].points[j]];
                for (i = 0; i < me->num_cables; i++) {
                    me->cables[i].p1 = point_map[me->cables[i].p1];
                    me->cables[i].p2 = point_map[me->cables[i].p2];
                }
                for (i = 0; i < me->num_links; i++) {
                    me->links[i].p1 = point_map[me->links[i].p1];
                    me->links[i].p2 = point_map[me->links[i].p2];
                }
                me->num_points = new_num_points;
            }
            printf("Panel %d and its unused points and links deleted\n", panel_idx + 1);
        }
        break;

    case MODE_DELETE_CABLE:
        {
            int i, j;
            int cable_idx = -1;
            double best_dist2 = 0.0;
            unsigned char removed_point[MAX_POINTS] = {0};

            for (i = 0; i < me->num_cables; i++) {
                int p1 = me->cables[i].p1;
                int p2 = me->cables[i].p2;
                int center_x, center_y;
                double dx, dy, dist2;
                if (p1 < 0 || p1 >= me->num_points || p2 < 0 || p2 >= me->num_points ||
                    !me->points[p1].used || !me->points[p2].used) continue;
                world_to_screen(me,
                    (me->points[p1].x + me->points[p2].x) / 2,
                    (me->points[p1].y + me->points[p2].y) / 2,
                    (me->points[p1].z + me->points[p2].z) / 2,
                    &center_x, &center_y);
                dx = x - center_x;
                dy = y - center_y;
                dist2 = dx * dx + dy * dy;
                if (cable_idx == -1 || dist2 < best_dist2) {
                    best_dist2 = dist2;
                    cable_idx = i;
                }
            }

            if (cable_idx == -1) {
                printf("No cable found\n");
                break;
            }

            save_state(me);
            removed_point[me->cables[cable_idx].p1] = 1;
            removed_point[me->cables[cable_idx].p2] = 1;
            memmove(&me->cables[cable_idx], &me->cables[cable_idx + 1],
                    (me->num_cables - cable_idx - 1) * sizeof(Cable));
            me->num_cables--;

            /* Garder les points encore utilisés par un panel ou un autre câble. */
            for (i = 0; i < me->num_panels; i++)
                for (j = 0; j < me->panels[i].num_points; j++) {
                    int idx = me->panels[i].points[j];
                    if (idx >= 0 && idx < me->num_points) removed_point[idx] = 0;
                }
            for (i = 0; i < me->num_cables; i++) {
                if (me->cables[i].p1 >= 0 && me->cables[i].p1 < me->num_points)
                    removed_point[me->cables[i].p1] = 0;
                if (me->cables[i].p2 >= 0 && me->cables[i].p2 < me->num_points)
                    removed_point[me->cables[i].p2] = 0;
            }

            for (i = 0; i < me->num_links; ) {
                int p1 = me->links[i].p1, p2 = me->links[i].p2;
                if ((p1 >= 0 && p1 < me->num_points && removed_point[p1]) ||
                    (p2 >= 0 && p2 < me->num_points && removed_point[p2])) {
                    memmove(&me->links[i], &me->links[i + 1],
                            (me->num_links - i - 1) * sizeof(Link));
                    me->num_links--;
                } else i++;
            }

            {
                int old_num_points = me->num_points;
                int new_num_points = 0;
                int point_map[MAX_POINTS];
                for (i = 0; i < old_num_points; i++) {
                    if (removed_point[i] || !me->points[i].used) {
                        point_map[i] = -1;
                    } else {
                        point_map[i] = new_num_points;
                        if (new_num_points != i) me->points[new_num_points] = me->points[i];
                        new_num_points++;
                    }
                }
                for (i = 0; i < me->num_panels; i++)
                    for (j = 0; j < me->panels[i].num_points; j++)
                        me->panels[i].points[j] = point_map[me->panels[i].points[j]];
                for (i = 0; i < me->num_cables; i++) {
                    me->cables[i].p1 = point_map[me->cables[i].p1];
                    me->cables[i].p2 = point_map[me->cables[i].p2];
                }
                for (i = 0; i < me->num_links; i++) {
                    me->links[i].p1 = point_map[me->links[i].p1];
                    me->links[i].p2 = point_map[me->links[i].p2];
                }
                me->num_points = new_num_points;
            }
            printf("Cable %d and its unused points and links deleted\n", cable_idx + 1);
        }
        break;

    case MODE_DELETE_LINK:
        {
            int i;
            int link_idx = -1;
            double best_dist2 = 0.0;

            for (i = 0; i < me->num_links; i++) {
                int p1 = me->links[i].p1;
                int p2 = me->links[i].p2;
                int center_x, center_y;
                double dx, dy, dist2;
                if (p1 < 0 || p1 >= me->num_points || p2 < 0 || p2 >= me->num_points ||
                    !me->points[p1].used || !me->points[p2].used) continue;
                world_to_screen(me,
                    (me->points[p1].x + me->points[p2].x) / 2,
                    (me->points[p1].y + me->points[p2].y) / 2,
                    (me->points[p1].z + me->points[p2].z) / 2,
                    &center_x, &center_y);
                dx = x - center_x;
                dy = y - center_y;
                dist2 = dx * dx + dy * dy;
                if (link_idx == -1 || dist2 < best_dist2) {
                    best_dist2 = dist2;
                    link_idx = i;
                }
            }

            if (link_idx == -1) {
                printf("No link found\n");
                break;
            }

            save_state(me);
            memmove(&me->links[link_idx], &me->links[link_idx + 1],
                    (me->num_links - link_idx - 1) * sizeof(Link));
            me->num_links--;
            printf("Link %d deleted\n", link_idx + 1);
        }
        break;

    case MODE_CREATE_POINT:
        {
            int j;
            int panel_idx, edge_idx;
            double t;
            Panel *panel;
            Point *a, *b, *new_point;
            int point_idx, next_slot, edge_type;

            if (!find_panel_edge_for_click(me, x, y, &panel_idx, &edge_idx, &t, TRUE)) {
                printf("Click inside a closed panel to create a point on its nearest edge\n");
                break;
            }
            panel = &me->panels[panel_idx];
            if (panel->num_points >= 50) {
                printf("Cannot create point: panel already has the maximum of 50 points\n");
                break;
            }
            if (me->num_points >= MAX_POINTS) {
                printf("Cannot create point: maximum number of points reached\n");
                break;
            }

            next_slot = (edge_idx + 1) % panel->num_points;
            a = &me->points[panel->points[edge_idx]];
            b = &me->points[panel->points[next_slot]];
            edge_type = panel->edge_types[edge_idx];
            save_state(me);

            point_idx = me->num_points++;
            new_point = &me->points[point_idx];
            new_point->x = (int)lrint(a->x + t * (b->x - a->x));
            new_point->y = (int)lrint(a->y + t * (b->y - a->y));
            new_point->z = (int)lrint(a->z + t * (b->z - a->z));
            new_point->u = a->u + t * (b->u - a->u);
            new_point->v = a->v + t * (b->v - a->v);
            new_point->type = a->type;
            new_point->selected = FALSE;
            new_point->used = TRUE;

            /* Insert after the selected edge's first endpoint. */
            for (j = panel->num_points; j > edge_idx + 1; j--) {
                panel->points[j] = panel->points[j - 1];
                panel->edge_types[j] = panel->edge_types[j - 1];
            }
            panel->points[edge_idx + 1] = point_idx;
            panel->edge_types[edge_idx] = edge_type;
            panel->edge_types[edge_idx + 1] = edge_type;
            panel->num_points++;
            printf("Point %d created on edge %d of panel %d\n",
                   point_idx + 1, edge_idx + 1, panel_idx + 1);
        }
        break;

    case MODE_CREATE_POINT_ON_CABLE:
        {
            int i, closest_cable = -1;
            int new_point_idx;
            double closest_dist2 = 0.0, closest_t = 0.0;

            if (me->num_cables == 0) {
                printf("No cable found\n");
                break;
            }
            if (me->num_points >= MAX_POINTS) {
                printf("Cannot split cable: maximum number of points reached\n");
                break;
            }
            if (me->num_cables >= MAX_CABLES) {
                printf("Cannot split cable: maximum number of cables reached\n");
                break;
            }

            /* Choisir le câble dont la projection est la plus proche du clic. */
            for (i = 0; i < me->num_cables; i++) {
                Cable *cable = &me->cables[i];
                Point *a, *b;
                int ax, ay, bx, by;
                double dx, dy, len2, t, px, py, ex, ey, dist2;

                if (cable->p1 < 0 || cable->p1 >= me->num_points ||
                    cable->p2 < 0 || cable->p2 >= me->num_points ||
                    !me->points[cable->p1].used || !me->points[cable->p2].used)
                    continue;

                a = &me->points[cable->p1];
                b = &me->points[cable->p2];
                world_to_screen(me, a->x, a->y, a->z, &ax, &ay);
                world_to_screen(me, b->x, b->y, b->z, &bx, &by);
                dx = bx - ax;
                dy = by - ay;
                len2 = dx * dx + dy * dy;
                t = len2 > 0.0 ? ((x - ax) * dx + (y - ay) * dy) / len2 : 0.0;
                if (t < 0.0) t = 0.0;
                if (t > 1.0) t = 1.0;
                px = ax + t * dx;
                py = ay + t * dy;
                ex = x - px;
                ey = y - py;
                dist2 = ex * ex + ey * ey;
                if (closest_cable < 0 || dist2 < closest_dist2) {
                    closest_cable = i;
                    closest_dist2 = dist2;
                    closest_t = t;
                }
            }

            if (closest_cable < 0) {
                printf("No valid cable found\n");
                break;
            }

            save_state(me);
            {
                Cable old_cable = me->cables[closest_cable];
                Point *a = &me->points[old_cable.p1];
                Point *b = &me->points[old_cable.p2];
                Point *new_point;
                Cable second_cable = old_cable;

                new_point_idx = me->num_points++;
                new_point = &me->points[new_point_idx];
                new_point->x = (int)lrint(a->x + closest_t * (b->x - a->x));
                new_point->y = (int)lrint(a->y + closest_t * (b->y - a->y));
                new_point->z = (int)lrint(a->z + closest_t * (b->z - a->z));
                new_point->u = a->u + closest_t * (b->u - a->u);
                new_point->v = a->v + closest_t * (b->v - a->v);
                new_point->type = a->type;
                new_point->selected = FALSE;
                new_point->used = TRUE;

                me->cables[closest_cable].p2 = new_point_idx;
                second_cable.p1 = new_point_idx;
                me->cables[me->num_cables++] = second_cable;
            }
            printf("Cable %d split at point %d; cable characteristics copied\n",
                   closest_cable + 1, new_point_idx + 1);
        }
        break;

    case MODE_PANEL:
        /* Ajouter un point au panele en cours */
        if (me->current_poly == -1) {
            /* Démarrer un nouveau panele */
            if (me->num_panels >= MAX_PANELS) {
                printf("Maximum number of panels reached\n");
                return;
            }
            me->current_poly = me->num_panels;
            me->panels[me->current_poly].num_points = 0;
            me->panels[me->current_poly].closed = FALSE;
            me->panels[me->current_poly].don_uv_loaded = FALSE;
            me->panels[me->current_poly].type = 1;  /* Type par défaut */
            me->panels[me->current_poly].T_stiffness = 25000;  /* T_stiffness par défaut */
            me->panels[me->current_poly].C_stiffness = 0;  /* C_stiffness par défaut */
            me->panels[me->current_poly].MOS = 0;  /* MOS par défaut */
            me->panels[me->current_poly].length = 0.4;  /* length par défaut */
            me->panels[me->current_poly].vol_mass = 1025;  /* vol_mass par défaut */
            me->panels[me->current_poly].diameter = 0.002;  /* diameter par défaut */
            me->panels[me->current_poly].knot_size = 0.0;  /* knot_size par défaut */
            me->panels[me->current_poly].cd = 1.2;  /* cd par défaut */
            me->panels[me->current_poly].f = 0.08;  /* f par défaut */
            me->panels[me->current_poly].meshing_step = 10;  /* meshing_step par défaut */
            me->panels[me->current_poly].meshing_type = 2;  /* meshing_type par défaut */
            /* Initialiser les types des côtés à 1 par défaut */
            for (int k = 0; k < 50; k++) {
                me->panels[me->current_poly].edge_types[k] = 1;
            }
            me->num_panels++;
        }

        /* Vérifier si on clique près du premier point (fermer le panele) */
        if (me->panels[me->current_poly].num_points > 2) {
            //int first_pt = me->panels[me->current_poly].points[0];
            int last_pt = me->num_points - 1;
            int wx, wy, wz;
            int dx, dy;
            screen_to_world(me, x, y, &wx, &wy, &wz);

            /* Comparer les coordonnées selon le plan de vue */
            switch (me->view_plane) {
                case 1:  /* Normal=X, écran montre Y,Z */
                    dx = wy - me->points[last_pt].y;
                    dy = wz - me->points[last_pt].z;
                    break;
                case 2:  /* Normal=Y, écran montre Z,X */
                    dx = wz - me->points[last_pt].z;
                    dy = wx - me->points[last_pt].x;
                    break;
                case 3:  /* Normal=Z, écran montre X,Y */
                default:
                    dx = wx - me->points[last_pt].x;
                    dy = wy - me->points[last_pt].y;
                    break;
            }

	    //printf("poly.num_points %d ",me->panels[me->current_poly].num_points);
	    //printf("last_pt %d ",last_pt);
	    //printf("me->num_points %d \n",me->num_points);
	    //printf("wx wy wz = %d %d %d\n",wx,wy,wz);
	    //printf(" x  y  z = %d %d %d\n",me->points[last_pt-1].x,me->points[last_pt-1].y,me->points[last_pt-1].z);
            //if (sqrt(dx*dx + dy*dy) < 10) {
            //if (sqrt(dx*dx + dy*dy) == 0) {
            if ((dx == 0) && (dy == 0)) {
                /* Sauvegarder l'état pour undo */
                save_state(me);
                me->panels[me->current_poly].closed = TRUE;
                me->current_poly = -1;
                printf("Panel closed\n");
                                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */

                return;
            }
        }

        /* Ajouter un nouveau point */
        add_point(me, x, y);
        point_idx = me->num_points - 1;
        me->panels[me->current_poly].points[me->panels[me->current_poly].num_points] = point_idx;
        me->panels[me->current_poly].num_points++;
	printf("me->num_points %d me->panels[me->current_poly].num_points %d\n",me->num_points,me->panels[me->current_poly].num_points);

        /* Redessiner */
                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
        break;

    case MODE_CABLE:
        /* Créer un cable entre deux points */
        if (me->temp_point == -1) {
            /* Premier point */
            point_idx = find_point(me, x, y, 1);
            if (point_idx == -1) {
                add_point(me, x, y);
                point_idx = me->num_points - 1;
            }
            me->temp_point = point_idx;
            printf("First point selected. Click for second point.\n");
        } else {
            /* Deuxième point */
            point_idx = find_point(me, x, y, 1);
            if (point_idx == -1) {
                add_point(me, x, y);
                point_idx = me->num_points - 1;
            }

            if (me->num_cables < MAX_CABLES) {
                /* Sauvegarder l'état pour undo */
                save_state(me);
                me->cables[me->num_cables].p1 = me->temp_point;
                me->cables[me->num_cables].p2 = point_idx;
                me->cables[me->num_cables].type = 1;  /* Type par défaut */
                me->cables[me->num_cables].T_stiffness = 62000000;
                me->cables[me->num_cables].C_stiffness = 1;
                me->cables[me->num_cables].length = 200;
                me->cables[me->num_cables].vol_mass = 4800;
                me->cables[me->num_cables].diameter = 0.026;
                me->cables[me->num_cables].cd = 1.8;
                me->cables[me->num_cables].f = 0.08;
                me->cables[me->num_cables].bars_number = 9;
                me->num_cables++;
                printf("Cable created\n");
            }
            me->temp_point = -1;

            /* Redessiner */
                        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
        }
        break;

    case MODE_LINK:
        /* Créer un lien entre deux points existants */
        point_idx = find_closest_point(me, x, y);
        if (point_idx == -1) {
            printf("Click on an existing point xy %d %d \n", x, y);
            return;
        }

        if (me->temp_point == -1) {
            me->temp_point = point_idx;
            printf("First point selected. Click on another point.\n");
        } else {
            if (me->num_links < MAX_LINKS) {
                /* Sauvegarder l'état pour undo */
                save_state(me);
                me->links[me->num_links].p1 = me->temp_point;
                me->links[me->num_links].p2 = point_idx;
                me->num_links++;
                printf("Link created\n");
            }
            me->temp_point = -1;

            /* Redessiner */
                        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
        }
        break;
    }
}

/* Ajuster le pan pour conserver le point du monde au centre de l'écran. */
void zoom_at_center(MyProgram *me, float new_zoom)
{
    float old_zoom = me->zoom_factor;
    float cx = me->draw_area_width / 2.0f;
    float cy = (me->draw_area_height - 1) / 2.0f;

    if (new_zoom < 0.1f) new_zoom = 0.1f;
    if (old_zoom <= 0.0f) old_zoom = 1.0f;
    me->pan_x = (int)lrintf(cx - (cx - me->pan_x) * new_zoom / old_zoom);
    me->pan_y = (int)lrintf(cy - (me->draw_area_height - 1) +
                            (me->draw_area_height - 1 + me->pan_y - cy) * new_zoom / old_zoom);
    me->zoom_factor = new_zoom;
}

void button_up(Widget w, int button, int x, int y, void *data)
{
    MyProgram *me = (MyProgram *)data;
    int i;

    /* Le bouton droit arrête uniquement le panning de la vue. */
    if (button == 3) {
        me->is_panning = FALSE;
        printf("Pan mode disabled\n");
        return;
    }

    /* Le relâchement gauche arrête le déplacement du panel. */
    if (button == 1 && me->is_moving_panel) {
        me->is_moving_panel = FALSE;
        printf("Panel move stopped\n");
    }
    if (button == 1 && me->is_moving_cable) {
        me->is_moving_cable = FALSE;
        printf("Cable move stopped\n");
    }
    if (button == 1 && me->is_moving_point) {
        me->is_moving_point = FALSE;
        printf("Point move stopped\n");
    }

    /* Finaliser la sélection rectangulaire en mode alignement */
    if (button == 1 && me->current_mode == MODE_ALIGN && me->selecting) {
        me->selecting = FALSE;
        screen_to_world(me, x, y, &me->select_x2, &me->select_y2, &me->select_z2);

        /* Calculer les min/max du rectangle selon le plan de vue */
        int min1, max1, min2, max2;
        int coord1, coord2;

        switch (me->view_plane) {
            case 1:  /* Normal=X, écran montre Y,Z */
                min1 = (me->select_y1 < me->select_y2) ? me->select_y1 : me->select_y2;
                max1 = (me->select_y1 > me->select_y2) ? me->select_y1 : me->select_y2;
                min2 = (me->select_z1 < me->select_z2) ? me->select_z1 : me->select_z2;
                max2 = (me->select_z1 > me->select_z2) ? me->select_z1 : me->select_z2;
        	printf("miny %d maxy %d\n", min1,max1);
        	printf("minz %d maxz %d\n", min2,max2);

                /* Sélectionner les points dans le rectangle */
                me->num_selected = 0;
                for (i = 0; i < me->num_points; i++) {
                    if (me->points[i].used) {
                        coord1 = me->points[i].y;
                        coord2 = me->points[i].z;
                        if (coord1 >= min1 && coord1 <= max1 && coord2 >= min2 && coord2 <= max2) {
                            me->points[i].selected = TRUE;
                            me->num_selected++;
                        } else {
                            me->points[i].selected = FALSE;
                        }
                    }
                }
                break;

            case 2:  /* Normal=Y, écran montre Z,X */
                min1 = (me->select_z1 < me->select_z2) ? me->select_z1 : me->select_z2;
                max1 = (me->select_z1 > me->select_z2) ? me->select_z1 : me->select_z2;
                min2 = (me->select_x1 < me->select_x2) ? me->select_x1 : me->select_x2;
                max2 = (me->select_x1 > me->select_x2) ? me->select_x1 : me->select_x2;
        	printf("minz %d maxz %d\n", min1,max1);
        	printf("minx %d maxx %d\n", min2,max2);

                /* Sélectionner les points dans le rectangle */
                me->num_selected = 0;
                for (i = 0; i < me->num_points; i++) {
                    if (me->points[i].used) {
                        coord1 = me->points[i].z;
                        coord2 = me->points[i].x;
                        if (coord1 >= min1 && coord1 <= max1 && coord2 >= min2 && coord2 <= max2) {
                            me->points[i].selected = TRUE;
                            me->num_selected++;
                        } else {
                            me->points[i].selected = FALSE;
                        }
                    }
                }
                break;

            case 3:  /* Normal=Z, écran montre X,Y */
            default:
                min1 = (me->select_x1 < me->select_x2) ? me->select_x1 : me->select_x2;
                max1 = (me->select_x1 > me->select_x2) ? me->select_x1 : me->select_x2;
                min2 = (me->select_y1 < me->select_y2) ? me->select_y1 : me->select_y2;
                max2 = (me->select_y1 > me->select_y2) ? me->select_y1 : me->select_y2;
        	printf("minx %d maxx %d\n", min1,max1);
        	printf("miny %d maxy %d\n", min2,max2);

                /* Sélectionner les points dans le rectangle */
                me->num_selected = 0;
                for (i = 0; i < me->num_points; i++) {
                    if (me->points[i].used) {
                        coord1 = me->points[i].x;
                        coord2 = me->points[i].y;
                        if (coord1 >= min1 && coord1 <= max1 && coord2 >= min2 && coord2 <= max2) {
                            me->points[i].selected = TRUE;
                            me->num_selected++;
                        } else {
                            me->points[i].selected = FALSE;
                        }
                    }
                }
                break;
        }

        printf("%d points selected\n", me->num_selected);

        /* Redessiner */
                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
    }
}

void mouse_motion(Widget w, int x, int y, void *data)
{
    MyProgram *me = (MyProgram *)data;

    if (me->is_moving_panel && me->moving_panel >= 0 &&
        me->moving_panel < me->num_panels) {
        Panel *panel = &me->panels[me->moving_panel];
        int dx_screen = x - me->last_mouse_x;
        int dy_screen = y - me->last_mouse_y;
        int dx_world = (int)lrint(dx_screen / me->zoom_factor);
        int dy_world = (int)lrint(-dy_screen / me->zoom_factor);
        int j, k;

        for (j = 0; j < panel->num_points; j++) {
            int point_idx = panel->points[j];
            int duplicate = FALSE;
            if (point_idx < 0 || point_idx >= me->num_points ||
                !me->points[point_idx].used)
                continue;
            for (k = 0; k < j; k++) {
                if (panel->points[k] == point_idx) {
                    duplicate = TRUE;
                    break;
                }
            }
            if (duplicate) continue;
            switch (me->view_plane) {
                case 1: me->points[point_idx].y += dx_world; me->points[point_idx].z += dy_world; break;
                case 2: me->points[point_idx].z += dx_world; me->points[point_idx].x += dy_world; break;
                default: me->points[point_idx].x += dx_world; me->points[point_idx].y += dy_world; break;
            }
        }
        me->last_mouse_x = x;
        me->last_mouse_y = y;
    }

    if (me->is_moving_cable && me->moving_cable >= 0 &&
        me->moving_cable < me->num_cables) {
        Cable *cable = &me->cables[me->moving_cable];
        int dx_screen = x - me->last_mouse_x;
        int dy_screen = y - me->last_mouse_y;
        int dx_world = (int)lrint(dx_screen / me->zoom_factor);
        int dy_world = (int)lrint(-dy_screen / me->zoom_factor);
        int endpoints[2] = {cable->p1, cable->p2};
        int j;

        for (j = 0; j < 2; j++) {
            int point_idx = endpoints[j];
            if (point_idx < 0 || point_idx >= me->num_points ||
                !me->points[point_idx].used || (j == 1 && point_idx == endpoints[0]))
                continue;
            switch (me->view_plane) {
                case 1: me->points[point_idx].y += dx_world; me->points[point_idx].z += dy_world; break;
                case 2: me->points[point_idx].z += dx_world; me->points[point_idx].x += dy_world; break;
                default: me->points[point_idx].x += dx_world; me->points[point_idx].y += dy_world; break;
            }
        }
        me->last_mouse_x = x;
        me->last_mouse_y = y;
    }

    if (me->is_moving_point && me->moving_point >= 0 &&
        me->moving_point < me->num_points && me->points[me->moving_point].used) {
        int dx_screen = x - me->last_mouse_x;
        int dy_screen = y - me->last_mouse_y;
        int dx_world = (int)lrint(dx_screen / me->zoom_factor);
        int dy_world = (int)lrint(-dy_screen / me->zoom_factor);
        Point *point = &me->points[me->moving_point];
        switch (me->view_plane) {
            case 1: point->y += dx_world; point->z += dy_world; break;
            case 2: point->z += dx_world; point->x += dy_world; break;
            default: point->x += dx_world; point->y += dy_world; break;
        }
        me->last_mouse_x = x;
        me->last_mouse_y = y;
    }

    /* Si on est en train de panner, déplacer la vue */
    if (me->is_panning) {
        int dx = x - me->last_mouse_x;
        int dy = y - me->last_mouse_y;

        me->pan_x += dx;
        me->pan_y += dy;

        me->last_mouse_x = x;
        me->last_mouse_y = y;

        /* Redessiner */
                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
    }

    /* Si on est en train de sélectionner, mettre à jour le rectangle */
    if (me->selecting) {
        screen_to_world(me, x, y, &me->select_x2, &me->select_y2, &me->select_z2);

        /* Redessiner */
                /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
    }
}

/* ===== CALLBACK POUR LE REDESSIN ===== */

void redisplay(Widget w, int width, int height, void *data)
{
    MyProgram *me = (MyProgram *)data;

    me->draw_area_width = width;
    me->draw_area_height = height;

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

/* ===== FONCTIONS AUXILIAIRES ===== */

int find_point(MyProgram *me, int x, int y, int tolerance)
{
    int i;
    int wx, wy, wz;
    screen_to_world(me, x, y, &wx, &wy, &wz);

    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used) {
            int dx, dy;

            /* Comparer les coordonnées selon le plan de vue */
            switch (me->view_plane) {
                case 1:  /* Normal=X, écran montre Y,Z */
                    dx = wy - me->points[i].y;
                    dy = wz - me->points[i].z;
                    break;
                case 2:  /* Normal=Y, écran montre Z,X */
                    dx = wz - me->points[i].z;
                    dy = wx - me->points[i].x;
                    break;
                case 3:  /* Normal=Z, écran montre X,Y */
                default:
                    dx = wx - me->points[i].x;
                    dy = wy - me->points[i].y;
                    break;
            }

            if (sqrt(dx*dx + dy*dy) < tolerance) {
                return i;
            }
        }
    }
    return -1;
}

int find_closest_point(MyProgram *me, int x, int y)
{
    int zi,zj,zk,trouve,p1;
    int wx, wy, wz;
    int min_dist,dist;
    min_dist = 1000;
    int the_i;
    screen_to_world(me, x, y, &wx, &wy, &wz);

    for (zi = 0; zi < me->num_points; zi++) {
    
    	trouve = -1;
    
 	//printf("zi %d trouve %d________________________________________\n", zi, trouve);
   
    
        for (zj = 0; zj < me->num_panels; zj++) 
        {
            Panel *poly = &me->panels[zj];
            for (zk = 0; zk < poly->num_points; zk++) 
            {
                p1 = poly->points[zk];
                if (p1 == zi) trouve = zi;
 		//printf("zi %d, zj %d zk %d p1 %d trouve %d num_points %d\n", zi, zj, zk, p1, trouve,poly->num_points);
            }
        }

    
    for (zj = 0; zj < me->num_cables; zj++) 
    {
        p1 = me->cables[zj].p1;
        if (p1 == zi) trouve = zi;
        p1 = me->cables[zj].p2;
        if (p1 == zi) trouve = zi;
    }
    
    
    
    
    
    
    
    
    
    
        if ((me->points[zi].used) && (trouve != -1)) {
            int dx, dy;

            /* Comparer les coordonnées selon le plan de vue */
            switch (me->view_plane) {
                case 1:  /* Normal=X, écran montre Y,Z */
                    dx = wy - me->points[zi].y;
                    dy = wz - me->points[zi].z;
                    break;
                case 2:  /* Normal=Y, écran montre Z,X */
                    dx = wz - me->points[zi].z;
                    dy = wx - me->points[zi].x;
                    break;
                case 3:  /* Normal=Z, écran montre X,Y */
                default:
                    dx = wx - me->points[zi].x;
                    dy = wy - me->points[zi].y;
                    break;
            }
	    dist = sqrt(dx*dx + dy*dy);
            if (dist < min_dist) {
            	min_dist = dist;
            	the_i = zi;
            }
        }
    }
    return the_i;
}

void add_point(MyProgram *me, int x, int y)
{
    int wx, wy, wz;

    if (me->num_points >= MAX_POINTS) {
        printf("Maximum number of points reached\n");
        return;
    }

    screen_to_world(me, x, y, &wx, &wy, &wz);
    me->points[me->num_points].x = wx;
    me->points[me->num_points].y = wy;
    me->points[me->num_points].z = wz;

    /* Initialiser u,v selon le plan de vue */
    switch (me->view_plane) {
        case 1:  /* Normal=X, écran montre Y,Z : u=Y, v=Z */
            me->points[me->num_points].u = (double)wy;
            me->points[me->num_points].v = (double)wz;
            break;
        case 2:  /* Normal=Y, écran montre Z,X : u=Z, v=X */
            me->points[me->num_points].u = (double)wz;
            me->points[me->num_points].v = (double)wx;
            break;
        case 3:  /* Normal=Z, écran montre X,Y : u=X, v=Y */
        default:
            me->points[me->num_points].u = (double)wx;
            me->points[me->num_points].v = (double)wy;
            break;
    }

    me->points[me->num_points].type = 1;        /* Type par défaut */
    me->points[me->num_points].selected = FALSE;
    me->points[me->num_points].used = TRUE;
    me->num_points++;
}

void draw_everything(MyProgram *me)
{
    int i, j, no;
    int sx1, sy1, sx2, sy2;
    float window_width, window_height, x_tick, y_tick;
    char num_str[16];
	//printf("me->draw_area_width %d me->draw_area_height %d  \n",me->draw_area_width ,me->draw_area_height);
	//printf("me->zoom_factor %f \n",me->zoom_factor);
	window_width = me->draw_area_width/me->zoom_factor;
	window_height = me->draw_area_height/me->zoom_factor;
	//printf("window_width %f window_height %f  \n",window_width ,window_heigth);

    /* Dessiner les axes selon le plan de vue */
    if (me->show_axes) {
        SetColor(BLACK);

        switch (me->view_plane) {
            case 1:  /* Normal=X, écran montre Y (horizontal) et Z (vertical) */
                /* Axe Y (horizontal) */
                world_to_screen(me, 0, -10000, 0, &sx1, &sy1);
                world_to_screen(me, 0, 10000, 0, &sx2, &sy2);
                DrawLine(sx1, sy1, sx2, sy2);
		if ((window_width>100) && (window_width<=1000))
			{
                	world_to_screen(me, 0, 100, 0, &sx1, &sy1);
                	DrawTextSized("Y", sx1, sy1 + 20, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				x_tick = no*100;
                		world_to_screen(me, 0, x_tick, 0, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1, sy1+5);
                		sprintf(num_str, "%3.0fpx", x_tick);
                		DrawTextSized(num_str, sx1, sy1 - 5, me->number_font_size);
				}
			}
		if ((window_width>10) && (window_width<=100))
			{
                	world_to_screen(me, 0, 10, 0, &sx1, &sy1);
                	DrawTextSized("Y", sx1, sy1 + 20, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				x_tick = no*10;
                		world_to_screen(me, 0, x_tick, 0, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1, sy1+5);
                		sprintf(num_str, "%2.0fpx", x_tick);
                		DrawTextSized(num_str, sx1, sy1 - 5, me->number_font_size);
				}
			}
		if ((window_width>1) && (window_width<=10))
			{
                	world_to_screen(me, 0, 1, 0, &sx1, &sy1);
                	DrawTextSized("Y", sx1, sy1 + 20, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				x_tick = no*1;
                		world_to_screen(me, 0, x_tick, 0, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1, sy1+5);
                		sprintf(num_str, "%1.0fpx", x_tick);
                		DrawTextSized(num_str, sx1, sy1 - 5, me->number_font_size);
				}
			}
		if ((window_width>0.1) && (window_width<=1))
			{
                	world_to_screen_float(me, 0, 0.1, 0, &sx1, &sy1);
	               	DrawTextSized("Y", sx1, sy1 + 20, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				x_tick = no*0.1;
				//printf("x_tick %f\n", x_tick);
                		world_to_screen_float(me, 0, x_tick, 0, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1, sy1+5);
                		sprintf(num_str, "%1.1fpx", x_tick);
                		DrawTextSized(num_str, sx1, sy1 - 5, me->number_font_size);
				}
			}

               /* Axe Z (vertical) */
                world_to_screen(me, 0, 0, -10000, &sx1, &sy1);
                world_to_screen(me, 0, 0, 10000, &sx2, &sy2);
                DrawLine(sx1, sy1, sx2, sy2);
		//printf("sx1 %d sy1 %d\n", sx1,sy1);
		if ((window_height>100) && (window_height<=1000))
			{
       	        	world_to_screen(me, 0, 0, 100, &sx1, &sy1);
                	DrawTextSized("Z", sx1 + 5, sy1, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				y_tick = no*100;
                		world_to_screen(me, 0, 0, y_tick, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1+5, sy1);
                		sprintf(num_str, "%3.0fpx", y_tick);
                		DrawTextSized(num_str, sx1 - 40, sy1, me->number_font_size);
				}
			}
		if ((window_height>10) && (window_height<=100))
			{
       	        	world_to_screen(me, 0, 0, 10, &sx1, &sy1);
                	DrawTextSized("Z", sx1 + 5, sy1, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				y_tick = no*10;
                		world_to_screen(me, 0, 0, y_tick, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1+5, sy1);
                		sprintf(num_str, "%2.0fpx", y_tick);
                		DrawTextSized(num_str, sx1 - 35, sy1, me->number_font_size);
				}
			}
		if ((window_height>1) && (window_height<=10))
			{
       	        	world_to_screen(me, 0, 0, 1, &sx1, &sy1);
                	DrawTextSized("Z", sx1 + 5, sy1, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				y_tick = no*1;
                		world_to_screen(me, 0, 0, y_tick, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1+5, sy1);
                		sprintf(num_str, "%1.0fpx", y_tick);
                		DrawTextSized(num_str, sx1 - 20, sy1, me->number_font_size);
				}
			}
		if ((window_height>0.1) && (window_height<=1))
			{
       	        	world_to_screen_float(me, 0, 0, 0.1, &sx1, &sy1);
                	DrawTextSized("Z", sx1 + 5, sy1, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				y_tick = no*0.1;
				//printf("y_tick %f\n", y_tick);
                		world_to_screen_float(me, 0, 0, y_tick, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1+5, sy1);
                		sprintf(num_str, "%1.1fpx", y_tick);
                		DrawTextSized(num_str, sx1 - 40, sy1, me->number_font_size);
				}
			}
                break;

            case 2:  /* Normal=Y, écran montre Z (horizontal) et X (vertical) */
                /* Axe Z (horizontal) */
                world_to_screen(me, 0, 0, -10000, &sx1, &sy1);
                world_to_screen(me, 0, 0, 10000, &sx2, &sy2);
                DrawLine(sx1, sy1, sx2, sy2);
		if ((window_width>100) && (window_width<=1000))
			{
                	world_to_screen(me, 0, 0, 100, &sx1, &sy1);
                	DrawTextSized("Z", sx1, sy1 + 20, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				x_tick = no*100;
                		world_to_screen(me, 0, 0, x_tick, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1, sy1+5);
                		sprintf(num_str, "%3.0fpx", x_tick);
                		DrawTextSized(num_str, sx1, sy1 - 5, me->number_font_size);
				}
			}
		if ((window_width>10) && (window_width<=100))
			{
                	world_to_screen(me, 0, 0, 10, &sx1, &sy1);
                	DrawTextSized("Z", sx1, sy1 + 20, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				x_tick = no*10;
                		world_to_screen(me, 0, 0, x_tick, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1, sy1+5);
                		sprintf(num_str, "%2.0fpx", x_tick);
                		DrawTextSized(num_str, sx1, sy1 - 5, me->number_font_size);
				}
			}
		if ((window_width>1) && (window_width<=10))
			{
                	world_to_screen(me, 0, 0, 1, &sx1, &sy1);
                	DrawTextSized("Z", sx1, sy1 + 20, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				x_tick = no*1;
                		world_to_screen(me, 0, 0, x_tick, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1, sy1+5);
                		sprintf(num_str, "%1.0fpx", x_tick);
                		DrawTextSized(num_str, sx1, sy1 - 5, me->number_font_size);
				}
			}
		if ((window_width>0.1) && (window_width<=1))
			{
                	world_to_screen_float(me, 0, 0, 0.1, &sx1, &sy1);
	               	DrawTextSized("Z", sx1, sy1 + 20, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				x_tick = no*0.1;
				//printf("x_tick %f\n", x_tick);
                		world_to_screen_float(me, 0, 0, x_tick, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1, sy1+5);
                		sprintf(num_str, "%1.1fpx", x_tick);
                		DrawTextSized(num_str, sx1, sy1 - 5, me->number_font_size);
				}
			}

                /* Axe X (vertical) */
                world_to_screen(me, -10000, 0, 0, &sx1, &sy1);
                world_to_screen(me, 10000, 0, 0, &sx2, &sy2);
                DrawLine(sx1, sy1, sx2, sy2);
		if ((window_height>100) && (window_height<=1000))
			{
       	        	world_to_screen(me, 100, 0, 0, &sx1, &sy1);
                	DrawTextSized("X", sx1 + 5, sy1, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				y_tick = no*100;
                		world_to_screen(me, y_tick, 0, 0, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1+5, sy1);
                		sprintf(num_str, "%3.0fpx", y_tick);
                		DrawTextSized(num_str, sx1 - 40, sy1, me->number_font_size);
				}
			}
		if ((window_height>10) && (window_height<=100))
			{
       	        	world_to_screen(me, 10, 0, 0, &sx1, &sy1);
                	DrawTextSized("X", sx1 + 5, sy1, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				y_tick = no*10;
                		world_to_screen(me, y_tick, 0, 0, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1+5, sy1);
                		sprintf(num_str, "%2.0fpx", y_tick);
                		DrawTextSized(num_str, sx1 - 35, sy1, me->number_font_size);
				}
			}
		if ((window_height>1) && (window_height<=10))
			{
       	        	world_to_screen(me, 1, 0, 0, &sx1, &sy1);
                	DrawTextSized("X", sx1 + 5, sy1, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				y_tick = no*1;
                		world_to_screen(me, y_tick, 0, 0, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1+5, sy1);
                		sprintf(num_str, "%1.0fpx", y_tick);
                		DrawTextSized(num_str, sx1 - 20, sy1, me->number_font_size);
				}
			}
		if ((window_height>0.1) && (window_height<=1))
			{
       	        	world_to_screen_float(me, 0.1, 0, 0, &sx1, &sy1);
                	DrawTextSized("X", sx1 + 5, sy1, me->number_font_size);
			for (no=-20;no<=20;no++)
				{
				y_tick = no*0.1;
                		world_to_screen_float(me, y_tick, 0, 0, &sx1, &sy1);
               			DrawLine(sx1, sy1, sx1+5, sy1);
                		sprintf(num_str, "%1.1fpx", y_tick);
                		DrawTextSized(num_str, sx1 - 40, sy1, me->number_font_size);
				}
			}
                break;

            case 3:  /* Normal=Z, écran montre X (horizontal) et Y (vertical) */
            default:
                /* Axe X (horizontal) */
{
    double zoom = me->zoom_factor;
    double x_min, x_max, y_min, y_max;
    double step, magnitude, fraction;
    double tick;
    int precision;
    int axis_x, axis_y;

    if (zoom <= 0.0) zoom = 1.0;

    /* Coordonnées visibles dans la fenêtre, plan X/Y. */
    x_min = -me->pan_x / zoom;
    x_max = (me->draw_area_width - 1 - me->pan_x) / zoom;
    y_min = me->pan_y / zoom;
    y_max = (me->draw_area_height - 1 + me->pan_y) / zoom;

    /* Choisir un intervalle agréable : 1, 2 ou 5 × une puissance de 10. */
    step = 80.0 / zoom;
    magnitude = pow(10.0, floor(log10(step)));
    fraction = step / magnitude;

    if (fraction <= 1.0)
        step = magnitude;
    else if (fraction <= 2.0)
        step = 2.0 * magnitude;
    else if (fraction <= 5.0)
        step = 5.0 * magnitude;
    else
        step = 10.0 * magnitude;

    precision = step >= 1.0 ? 0 :
                step >= 0.1 ? 1 :
                step >= 0.01 ? 2 : 3;

    /* Dessiner les axes sur la zone visible. */
    world_to_screen_float(me, x_min, 0, 0, &sx1, &sy1);
    world_to_screen_float(me, x_max, 0, 0, &sx2, &sy2);
    DrawLine(sx1, sy1, sx2, sy2);
    axis_y = sy1;

    world_to_screen_float(me, 0, y_min, 0, &sx1, &sy1);
    world_to_screen_float(me, 0, y_max, 0, &sx2, &sy2);
    DrawLine(sx1, sy1, sx2, sy2);
    axis_x = sx1;

    /* Graduations et valeurs de l'axe X. */
    tick = ceil(x_min / step) * step;
    for (; tick <= x_max; tick += step) {
        char label[32];
        world_to_screen_float(me, tick, 0, 0, &sx1, &sy1);
        DrawLine(sx1, sy1 - 4, sx1, sy1 + 4);
        snprintf(label, sizeof(label), "%.*fpx", precision, tick);
        DrawTextSized(label, sx1 - 15, sy1 + 8, me->number_font_size);
    }

    /* Graduations et valeurs de l'axe Y. */
    tick = ceil(y_min / step) * step;
    for (; tick <= y_max; tick += step) {
        char label[32];
        world_to_screen_float(me, 0, tick, 0, &sx1, &sy1);
        DrawLine(sx1 - 4, sy1, sx1 + 4, sy1);
        snprintf(label, sizeof(label), "%.*fpx", precision, tick);
        DrawTextSized(label, sx1 - 42, sy1 - 5, me->number_font_size);
    }

    DrawTextSized("X", me->draw_area_width - 20, axis_y - 15, me->number_font_size);
    DrawTextSized("Y", axis_x + 8, 10, me->number_font_size);
}
                break;
        }

        /* Marquer l'origine */
        //world_to_screen(me, 0, 0, 0, &sx1, &sy1);
        //DrawLine(sx1-5, sy1, sx1+5, sy1);
        //DrawLine(sx1, sy1-5, sx1, sy1+5);
        //DrawTextSized("0", sx1-10, sy1+15, me->number_font_size);
    }

    /* Dessiner les paneles EN PREMIER (en arrière-plan) */
    if (me->show_panels) {
        SetColor(BLUE);
        for (i = 0; i < me->num_panels; i++) {
            Panel *poly = &me->panels[i];
            for (j = 0; j < poly->num_points - 1; j++) {
                int p1 = poly->points[j];
                int p2 = poly->points[j+1];
                world_to_screen(me, me->points[p1].x, me->points[p1].y, me->points[p1].z, &sx1, &sy1);
                world_to_screen(me, me->points[p2].x, me->points[p2].y, me->points[p2].z, &sx2, &sy2);
                SetColor(BLUE);
                DrawLine(sx1, sy1, sx2, sy2);
            }
            /* Fermer le panele si nécessaire */
            if (poly->closed && poly->num_points > 0) {
                int p1 = poly->points[poly->num_points-1];
                int p2 = poly->points[0];
                world_to_screen(me, me->points[p1].x, me->points[p1].y, me->points[p1].z, &sx1, &sy1);
                world_to_screen(me, me->points[p2].x, me->points[p2].y, me->points[p2].z, &sx2, &sy2);
                SetColor(BLUE);
                DrawLine(sx1, sy1, sx2, sy2);
            }
        }
    }

    /* Mettre en évidence le côté sélectionné (mode UV) */
    if (me->selected_poly >= 0 && me->selected_edge >= 0) {
        Panel *poly = &me->panels[me->selected_poly];
        int edge_idx = me->selected_edge;
        int p1_idx, p2_idx;

        /* Déterminer les indices des points de ce côté */
        if (edge_idx < poly->num_points - 1) {
            p1_idx = poly->points[edge_idx];
            p2_idx = poly->points[edge_idx + 1];
        } else {
            /* Dernier côté (retour au début si fermé) */
            p1_idx = poly->points[poly->num_points - 1];
            p2_idx = poly->points[0];
        }

        /* Dessiner le côté sélectionné en rouge */
        SetColor(RED);
        world_to_screen(me, me->points[p1_idx].x, me->points[p1_idx].y, me->points[p1_idx].z, &sx1, &sy1);
        world_to_screen(me, me->points[p2_idx].x, me->points[p2_idx].y, me->points[p2_idx].z, &sx2, &sy2);
        DrawLine(sx1, sy1, sx2, sy2);

        /* Dessiner les extrémités en rouge (pixels uniques) */
        SetColor(RED);
        DrawPixel(sx1, sy1);
        DrawPixel(sx2, sy2);
    }

    /* Dessiner les cables */
    if (me->show_cables) {
        SetColor(GREEN);
        for (i = 0; i < me->num_cables; i++) {
            int p1 = me->cables[i].p1;
            int p2 = me->cables[i].p2;
            world_to_screen(me, me->points[p1].x, me->points[p1].y, me->points[p1].z, &sx1, &sy1);
            world_to_screen(me, me->points[p2].x, me->points[p2].y, me->points[p2].z, &sx2, &sy2);
            DrawLine(sx1, sy1, sx2, sy2);
        }
    }

    /* Dessiner les liens (en rouge pointillé) */
    if (me->show_links) {
        SetColor(RED);
        for (i = 0; i < me->num_links; i++) {
            int p1 = me->links[i].p1;
            int p2 = me->links[i].p2;
            int wx1 = me->points[p1].x;
            int wy1 = me->points[p1].y;
            int wz1 = me->points[p1].z;
            int wx2 = me->points[p2].x;
            int wy2 = me->points[p2].y;
            int wz2 = me->points[p2].z;
            int steps = 10;
            for (j = 0; j < steps; j += 2) {
                int wxa = wx1 + (wx2-wx1)*j/steps;
                int wya = wy1 + (wy2-wy1)*j/steps;
                int wza = wz1 + (wz2-wz1)*j/steps;
                int wxb = wx1 + (wx2-wx1)*(j+1)/steps;
                int wyb = wy1 + (wy2-wy1)*(j+1)/steps;
                int wzb = wz1 + (wz2-wz1)*(j+1)/steps;
                world_to_screen(me, wxa, wya, wza, &sx1, &sy1);
                world_to_screen(me, wxb, wyb, wzb, &sx2, &sy2);
                DrawLine(sx1, sy1, sx2, sy2);
            }
        }
    }

    /* Dessiner les numéros des points */
    if (me->show_point_numbers) {
        SetColor(BLACK);
        for (i = 0; i < me->num_points; i++) {
            if (me->points[i].used) {
                int sx, sy;
                char num_str[16];
                world_to_screen(me, me->points[i].x, me->points[i].y, me->points[i].z, &sx, &sy);
                sprintf(num_str, "%d", i+1);
                DrawTextSized(num_str, sx + 8, sy - 8, me->number_font_size);
            }
        }
    }

    /* Dessiner les numéros des paneles */
    if (me->show_panel_numbers) {
        SetColor(BLUE);
        for (i = 0; i < me->num_panels; i++) {
            if (me->panels[i].num_points > 0) {
                /* Calculer le centre du panele */
                int center_x = 0, center_y = 0, center_z = 0;
                int sx, sy;
                char num_str[16];
                for (j = 0; j < me->panels[i].num_points; j++) {
                    int p_idx = me->panels[i].points[j];
                    center_x += me->points[p_idx].x;
                    center_y += me->points[p_idx].y;
                    center_z += me->points[p_idx].z;
                }
                center_x /= me->panels[i].num_points;
                center_y /= me->panels[i].num_points;
                center_z /= me->panels[i].num_points;
                world_to_screen(me, center_x, center_y, center_z, &sx, &sy);
                sprintf(num_str, "P%d", i+1);
                DrawTextSized(num_str, sx, sy, me->number_font_size);
            }
        }
    }

    /* Dessiner les numéros des cables */
    if (me->show_cable_numbers) {
        SetColor(GREEN);
        for (i = 0; i < me->num_cables; i++) {
            /* Calculer le milieu du cable */
            int p1 = me->cables[i].p1;
            int p2 = me->cables[i].p2;
            int mid_x = (me->points[p1].x + me->points[p2].x) / 2;
            int mid_y = (me->points[p1].y + me->points[p2].y) / 2;
            int mid_z = (me->points[p1].z + me->points[p2].z) / 2;
            int sx, sy;
            char num_str[16];
            world_to_screen(me, mid_x, mid_y, mid_z, &sx, &sy);
            sprintf(num_str, "S%d", i+1);
            DrawTextSized(num_str, sx, sy, me->number_font_size);
        }
    }

    /* Dessiner les numéros des interconnections (groupes de liens connectés) */
    if (me->show_link_numbers && me->num_links > 0) {
        int (*adjacency)[MAX_POINTS] = calloc(MAX_POINTS, sizeof *adjacency);
        int visited[MAX_POINTS] = {0};
        int (*components)[MAX_POINTS] = calloc(MAX_LINKS, sizeof *components);
        int comp_sizes[MAX_LINKS] = {0};
        int num_components = 0;
        int k;

        if (adjacency == NULL || components == NULL) {
            free(adjacency);
            free(components);
        } else {
        /* Construire la matrice d'adjacence */
        for (i = 0; i < me->num_links; i++) {
            int p1 = me->links[i].p1;
            int p2 = me->links[i].p2;
            if (p1 < 0 || p1 >= me->num_points || p2 < 0 || p2 >= me->num_points)
                continue;
            adjacency[p1][p2] = 1;
            adjacency[p2][p1] = 1;
        }

        /* Trouver les composantes connexes avec DFS */
        for (i = 0; i < me->num_points; i++) {
            if (me->points[i].used && !visited[i]) {
                int has_link = 0;
                /* Vérifier si ce nœud a au moins un lien */
                for (j = 0; j < me->num_points; j++) {
                    if (adjacency[i][j]) {
                        has_link = 1;
                        break;
                    }
                }

                if (has_link) {
                    comp_sizes[num_components] = 0;
                    dfs_interconnection(i, visited, adjacency, components[num_components],
                                      &comp_sizes[num_components], me->num_points);
                    num_components++;
                }
            }
        }

        /* Afficher le numéro de chaque interconnection */
        SetColor(RED);
        for (i = 0; i < num_components; i++) {
            /* Calculer le centre du groupe d'interconnection */
            int center_x = 0, center_y = 0, center_z = 0;
            int sx, sy;
            char num_str[16];

            for (k = 0; k < comp_sizes[i]; k++) {
                int p_idx = components[i][k];
                center_x += me->points[p_idx].x;
                center_y += me->points[p_idx].y;
                center_z += me->points[p_idx].z;
            }
            center_x /= comp_sizes[i];
            center_y /= comp_sizes[i];
            center_z /= comp_sizes[i];

            world_to_screen(me, center_x, center_y, center_z, &sx, &sy);
            sprintf(num_str, "I%d", i+1);
            DrawTextSized(num_str, sx, sy, me->number_font_size);
        }
        free(adjacency);
        free(components);
        }
    }

    /* Dessiner les types des points */
    if (me->show_point_types) {
        SetColor(BLACK);
        for (i = 0; i < me->num_points; i++) {
            if (me->points[i].used) {
                int sx, sy;
                char type_str[16];
                world_to_screen(me, me->points[i].x, me->points[i].y, me->points[i].z, &sx, &sy);
                sprintf(type_str, "T%d", me->points[i].type);
                DrawTextSized(type_str, sx + 8, sy + 8, me->number_font_size);
            }
        }
    }

    /* Dessiner les types des paneles */
    if (me->show_panel_types) {
        SetColor(BLUE);
        for (i = 0; i < me->num_panels; i++) {
            if (me->panels[i].num_points > 0) {
                /* Calculer le centre du panele */
                int center_x = 0, center_y = 0, center_z = 0;
                int sx, sy;
                char type_str[16];
                for (j = 0; j < me->panels[i].num_points; j++) {
                    int p_idx = me->panels[i].points[j];
                    center_x += me->points[p_idx].x;
                    center_y += me->points[p_idx].y;
                    center_z += me->points[p_idx].z;
                }
                center_x /= me->panels[i].num_points;
                center_y /= me->panels[i].num_points;
                center_z /= me->panels[i].num_points;
                world_to_screen(me, center_x, center_y, center_z, &sx, &sy);
                sprintf(type_str, "T%d", me->panels[i].type);
                DrawTextSized(type_str, sx, sy + 15, me->number_font_size);
            }
        }
    }

    /* Dessiner les types des côtés des paneles */
    if (me->show_edge_types) {
        SetColor(BLUE);
        for (i = 0; i < me->num_panels; i++) {
            Panel *poly = &me->panels[i];
            /* Dessiner le type de chaque côté */
            for (j = 0; j < poly->num_points; j++) {
                int p1 = poly->points[j];
                int p2 = poly->points[(j+1) % poly->num_points];
                if (j == poly->num_points - 1 && !poly->closed) break;

                /* Calculer le milieu du côté */
                int mid_x = (me->points[p1].x + me->points[p2].x) / 2;
                int mid_y = (me->points[p1].y + me->points[p2].y) / 2;
                int mid_z = (me->points[p1].z + me->points[p2].z) / 2;
                int sx, sy;
                char type_str[16];
                world_to_screen(me, mid_x, mid_y, mid_z, &sx, &sy);
                sprintf(type_str, "T%d", poly->edge_types[j]);
                DrawTextSized(type_str, sx, sy, me->number_font_size);
            }
        }
    }

    /* Dessiner les types des cables */
    if (me->show_cable_types) {
        SetColor(GREEN);
        for (i = 0; i < me->num_cables; i++) {
            /* Calculer le milieu du cable */
            int p1 = me->cables[i].p1;
            int p2 = me->cables[i].p2;
            int mid_x = (me->points[p1].x + me->points[p2].x) / 2;
            int mid_y = (me->points[p1].y + me->points[p2].y) / 2;
            int mid_z = (me->points[p1].z + me->points[p2].z) / 2;
            int sx, sy;
            char type_str[16];
            world_to_screen(me, mid_x, mid_y, mid_z, &sx, &sy);
            sprintf(type_str, "T%d", me->cables[i].type);
            DrawTextSized(type_str, sx, sy + 15, me->number_font_size);
        }
    }

    /* Dessiner les points D'ABORD */
    if (me->show_points) {
        for (i = 0; i < me->num_points; i++) {
            if (me->points[i].used) {
                int sx, sy;
                world_to_screen(me, me->points[i].x, me->points[i].y, me->points[i].z, &sx, &sy);

                /* Couleur selon sélection */
                if (me->points[i].selected) {
                    SetColor(RED);
                } else {
                    SetColor(BLACK);
                }

                /* Dessiner un petit carré autour du point */
                int size = (int)(3 * me->zoom_factor);
                if (size < 2) size = 2;
                size = 5;
                DrawLine(sx-size, sy-size, sx+size, sy-size);
                DrawLine(sx+size, sy-size, sx+size, sy+size);
                DrawLine(sx+size, sy+size, sx-size, sy+size);
                DrawLine(sx-size, sy+size, sx-size, sy-size);
            }
        }
    }

    /* Afficher les coordonnées UV aux sommets des panels */
    if (me->show_u_coordinates || me->show_v_coordinates) {
        SetColor(BLACK);
        for (i = 0; i < me->num_panels; i++) {
            Panel *panel = &me->panels[i];
            for (j = 0; j < panel->num_points; j++) {
                int point_idx = panel->points[j];
                int sx, sy;
                int text_y = 0;
                char coordinate_text[48];
                if (point_idx < 0 || point_idx >= me->num_points ||
                    !me->points[point_idx].used)
                    continue;
                world_to_screen(me, me->points[point_idx].x,
                                me->points[point_idx].y,
                                me->points[point_idx].z, &sx, &sy);
                if (me->show_u_coordinates) {
                    sprintf(coordinate_text, "U=%.2f", me->points[point_idx].u);
                    DrawTextSized(coordinate_text, sx + 8, sy + 16, me->number_font_size);
                    text_y = 16;
                }
                if (me->show_v_coordinates) {
                    sprintf(coordinate_text, "V=%.2f", me->points[point_idx].v);
                    DrawTextSized(coordinate_text, sx + 8, sy + text_y + 16, me->number_font_size);
                }
            }
        }
    }

    /* Dessiner le rectangle de sélection en cours */
    if (me->selecting) {
        int sx1, sy1, sx2, sy2;
        world_to_screen(me, me->select_x1, me->select_y1, me->select_z1, &sx1, &sy1);
        world_to_screen(me, me->select_x2, me->select_y2, me->select_z2, &sx2, &sy2);

        SetColor(RED);
        DrawLine(sx1, sy1, sx2, sy1);
        DrawLine(sx2, sy1, sx2, sy2);
        DrawLine(sx2, sy2, sx1, sy2);
        DrawLine(sx1, sy2, sx1, sy1);
    }
}

/* ===== FONCTIONS DE CONVERSION DE COORDONNÉES ===== */

void screen_to_world(MyProgram *me, int sx, int sy, int *wx, int *wy, int *wz)
{
    /* Convertir les coordonnées écran en coordonnées monde (avec zoom et pan) */
    /* en fonction du plan de vue actuel */
    int screen_to_world_x = (int)((sx - me->pan_x) / me->zoom_factor);
    int screen_to_world_y = (int)((me->draw_area_height - 1 + me->pan_y - sy) / me->zoom_factor);

    switch (me->view_plane) {
        case 1:  /* Normal=X, écran montre Y (horizontal) et Z (vertical) */
            *wx = 0;  /* La coordonnée X reste inchangée, sera mise à jour par l'appelant si nécessaire */
            *wy = screen_to_world_x;
            *wz = screen_to_world_y;
            break;
        case 2:  /* Normal=Y, écran montre Z (horizontal) et X (vertical) */
            *wx = screen_to_world_y;
            *wy = 0;  /* La coordonnée Y reste inchangée, sera mise à jour par l'appelant si nécessaire */
            *wz = screen_to_world_x;
            break;
        case 3:  /* Normal=Z, écran montre X (horizontal) et Y (vertical) */
        default:
            *wx = screen_to_world_x;
            *wy = screen_to_world_y;
            *wz = 0;  /* La coordonnée Z reste inchangée, sera mise à jour par l'appelant si nécessaire */
            break;
    }
}

void world_to_screen(MyProgram *me, int wx, int wy, int wz, int *sx, int *sy)
{
    /* Convertir les coordonnées monde en coordonnées écran (avec zoom et pan) */
    /* en fonction du plan de vue actuel */
    int world_x, world_y;

    switch (me->view_plane) {
        case 1:  /* Normal=X, écran montre Y (horizontal) et Z (vertical) */
            world_x = wy;
            world_y = wz;
            break;
        case 2:  /* Normal=Y, écran montre Z (horizontal) et X (vertical) */
            world_x = wz;
            world_y = wx;
            break;
        case 3:  /* Normal=Z, écran montre X (horizontal) et Y (vertical) */
        default:
            world_x = wx;
            world_y = wy;
            break;
    }

    *sx = (int)(world_x * me->zoom_factor + me->pan_x);
    *sy = (int)(me->draw_area_height - 1 - world_y * me->zoom_factor + me->pan_y);
}

void world_to_screen_float(MyProgram *me, float wx, float wy, float wz, int *sx, int *sy)
{
    /* Convertir les coordonnées monde en coordonnées écran (avec zoom et pan) */
    /* en fonction du plan de vue actuel */
    float world_x, world_y;

    switch (me->view_plane) {
        case 1:  /* Normal=X, écran montre Y (horizontal) et Z (vertical) */
            world_x = wy;
            world_y = wz;
            break;
        case 2:  /* Normal=Y, écran montre Z (horizontal) et X (vertical) */
            world_x = wz;
            world_y = wx;
            break;
        case 3:  /* Normal=Z, écran montre X (horizontal) et Y (vertical) */
        default:
            world_x = wx;
            world_y = wy;
            break;
    }

    *sx = (int)(world_x * me->zoom_factor + me->pan_x);
    *sy = (int)(me->draw_area_height - 1 - world_y * me->zoom_factor + me->pan_y);
}

/* ===== CALLBACKS POUR LE ZOOM ===== */

void zoom_in(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->zoom_factor *= 1.2;
    printf("Zoom: %.2fx\n", me->zoom_factor);
    
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void zoom_out(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->zoom_factor /= 1.2;
    if (me->zoom_factor < 0.1) me->zoom_factor = 0.1;
    printf("Zoom: %.2fx\n", me->zoom_factor);
    
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void zoom_reset(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *zoom_str;
    float new_zoom;

    /* Demander à l'utilisateur le niveau de zoom désiré */
    zoom_str = GetString("Desired zoom level (e.g.: 1.0 for 100%, 1.5 for 150%):", "1.0");
    if (!zoom_str) {
        printf("Zoom reset cancelled\n");
        return;
    }

    new_zoom = atof(zoom_str);

    /* Vérifier que le zoom est dans une plage raisonnable */
    if (new_zoom < 0.1) new_zoom = 0.1;
    //if (new_zoom > 10.0) new_zoom = 10.0;
    if (new_zoom > 1000.0) new_zoom = 1000.0;

    me->zoom_factor = new_zoom;
    me->pan_x = 0;
    me->pan_y = 0;
    printf("Zoom set to %.2fx\n", me->zoom_factor);

    free(zoom_str);

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void zoom_pixel_m(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *zoom_str;
    float new_zoom;

    /* Demander à l'utilisateur le niveau de zoom désiré */
    zoom_str = GetString("Desired pixel/m:", "10");
    if (!zoom_str) {
        printf("Zoom reset cancelled\n");
        return;
    }

    new_zoom = atof(zoom_str);

    /* Vérifier que le zoom est dans une plage raisonnable */
    if (new_zoom < 0.0) new_zoom = fabs(new_zoom);
 
    me->zoom_pixel_m = new_zoom;
    printf(" %.2f pixel/m\n", me->zoom_pixel_m);

    free(zoom_str);

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

/* ===== CALLBACKS POUR L'AFFICHAGE ===== */

void toggle_points(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_points = !me->show_points;
    printf("Point display: %s\n", me->show_points ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_panels(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_panels = !me->show_panels;
    printf("Panel display: %s\n", me->show_panels ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_cables(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_cables = !me->show_cables;
    printf("Cable display: %s\n", me->show_cables ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_links(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_links = !me->show_links;
    printf("Interconnection display: %s\n", me->show_links ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_axes(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_axes = !me->show_axes;
    printf("Axes display: %s\n", me->show_axes ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

/* ===== CALLBACKS POUR L'AFFICHAGE DES NUMÉROS ===== */

void toggle_point_numbers(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_point_numbers = !me->show_point_numbers;
    printf("Point numbers display: %s\n", me->show_point_numbers ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_panel_numbers(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_panel_numbers = !me->show_panel_numbers;
    printf("Panel numbers display: %s\n", me->show_panel_numbers ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_cable_numbers(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_cable_numbers = !me->show_cable_numbers;
    printf("Cable numbers display: %s\n", me->show_cable_numbers ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_link_numbers(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_link_numbers = !me->show_link_numbers;
    printf("Interconnection numbers display: %s\n", me->show_link_numbers ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

/* ===== CALLBACKS POUR L'AFFICHAGE DES TYPES ===== */

void toggle_point_types(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_point_types = !me->show_point_types;
    printf("Affichage des types de points: %s\n", me->show_point_types ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_panel_types(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_panel_types = !me->show_panel_types;
    printf("Affichage des types de paneles: %s\n", me->show_panel_types ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_edge_types(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_edge_types = !me->show_edge_types;
    printf("Edge types display: %s\n", me->show_edge_types ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void toggle_cable_types(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->show_cable_types = !me->show_cable_types;
    printf("Cable types display: %s\n", me->show_cable_types ? "ON" : "OFF");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

/* ===== CALLBACKS POUR FILE (SAVE/LOAD) ===== */

/* Fonction auxiliaire pour DFS (parcours en profondeur) */
void dfs_interconnection(int node, int *visited, int adjacency[MAX_POINTS][MAX_POINTS],
                         int *component, int *comp_size, int num_points)
{
    int i;
    visited[node] = 1;
    component[(*comp_size)++] = node;

    for (i = 0; i < num_points; i++) {
        if (adjacency[node][i] && !visited[i]) {
            dfs_interconnection(i, visited, adjacency, component, comp_size, num_points);
        }
    }
}

void save_file(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *filename;
    FILE *fp;
    int i, j;
    int point_map[MAX_POINTS];
    int saved_point_count = 0;

    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used)
            point_map[i] = saved_point_count++;
        else
            point_map[i] = -1;
    }

    filename = GetString("Filename to save:", me->current_filename);

    if (!filename) {
        printf("Save cancelled\n");
        return;
    }

    fp = fopen(filename, "w");
    if (!fp) {
        printf("Error: cannot open file %s\n", filename);
        free(filename);
        return;
    }

    /* Sauvegarder le plan de vue */
    fprintf(fp, "VIEW_PLANE %d\n", me->view_plane);

    /* Sauvegarder les points */
    fprintf(fp, "POINTS %d\n", saved_point_count);
    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used) {
            fprintf(fp, "%d %d %d %d %.6f %.6f\n", me->points[i].x, me->points[i].y, me->points[i].z, me->points[i].type,
                    me->points[i].u, me->points[i].v);
        }
    }

    /* Sauvegarder les paneles */
    fprintf(fp, "PANELS %d\n", me->num_panels);
    for (i = 0; i < me->num_panels; i++) {
        fprintf(fp, "%d %d %d", me->panels[i].num_points, me->panels[i].closed, me->panels[i].type);
        /* Sauvegarder les indices des points (numérotation à partir de 1) */
        for (j = 0; j < me->panels[i].num_points; j++) {
            int point_idx = me->panels[i].points[j];
            fprintf(fp, " %d", point_map[point_idx] + 1);
        }
        /* Sauvegarder les types des côtés */
        for (j = 0; j < me->panels[i].num_points; j++) {
            fprintf(fp, " %d", me->panels[i].edge_types[j]);
        }
        fprintf(fp, "\n");
    }

    /* Sauvegarder les cables */
    fprintf(fp, "CABLES %d\n", me->num_cables);
    for (i = 0; i < me->num_cables; i++) {
        fprintf(fp, "%d %d %d\n", point_map[me->cables[i].p1] + 1,
                point_map[me->cables[i].p2] + 1, me->cables[i].type);
    }

    /* Trouver et sauvegarder les interconnections (composantes connexes) */
    if (me->num_links > 0) {
        /* Allouer dynamiquement pour éviter stack overflow */
        int (*adjacency)[MAX_POINTS] = calloc(MAX_POINTS, sizeof(int[MAX_POINTS]));
        int *visited = calloc(MAX_POINTS, sizeof(int));
        int (*components)[MAX_POINTS] = calloc(MAX_LINKS, sizeof(int[MAX_POINTS]));
        int comp_sizes[MAX_LINKS] = {0};
        int num_components = 0;

        if (!adjacency || !visited || !components) {
            printf("Error: memory allocation failed\n");
            if (adjacency) free(adjacency);
            if (visited) free(visited);
            if (components) free(components);
            fclose(fp);
            free(filename);
            return;
        }

        /* Construire la matrice d'adjacence */
        for (i = 0; i < me->num_links; i++) {
            int p1 = me->links[i].p1;
            int p2 = me->links[i].p2;
            adjacency[p1][p2] = 1;
            adjacency[p2][p1] = 1;
        }

        /* Trouver les composantes connexes avec DFS */
        for (i = 0; i < me->num_points; i++) {
            if (me->points[i].used && !visited[i]) {
                int has_link = 0;
                /* Vérifier si ce nœud a au moins un lien */
                for (j = 0; j < me->num_points; j++) {
                    if (adjacency[i][j]) {
                        has_link = 1;
                        break;
                    }
                }

                if (has_link) {
                    comp_sizes[num_components] = 0;
                    dfs_interconnection(i, visited, adjacency, components[num_components],
                                      &comp_sizes[num_components], me->num_points);
                    num_components++;
                }
            }
        }

        /* Sauvegarder au format INTERCONNECTIONS (numérotation à partir de 1) */
        fprintf(fp, "INTERCONNECTIONS %d\n", num_components);
        for (i = 0; i < num_components; i++) {
            fprintf(fp, "%d", comp_sizes[i]);
            for (j = 0; j < comp_sizes[i]; j++) {
                fprintf(fp, " %d", point_map[components[i][j]] + 1);
            }
            fprintf(fp, "\n");
        }

        /* Libérer la mémoire */
        free(adjacency);
        free(visited);
        free(components);
    } else {
        fprintf(fp, "INTERCONNECTIONS 0\n");
    }

    fclose(fp);

    /* Créer et sauvegarder le fichier .don associé */
    {
        char don_filename[512];
        char *dot;
        FILE *fp_don;

        /* Copier le nom de fichier et remplacer l'extension par .don */
        strncpy(don_filename, filename, sizeof(don_filename) - 1);
        don_filename[sizeof(don_filename) - 1] = '\0';

        dot = strrchr(don_filename, '.');
        if (dot != NULL) {
            strcpy(dot, ".don");
        } else {
            strcat(don_filename, ".don");
        }

        /* Ouvrir et écrire dans le fichier .don */
        fp_don = fopen(don_filename, "w");
        if (fp_don) {
            int panel_num, node_num, pt_idx;

            fprintf(fp_don, "design in the plane normal to axis: %d\n\n", me->view_plane);
            fprintf(fp_don, "panels number: %d\n\n", me->num_panels);
	    printf("me->zoom_pixel_m=%f\n", me->zoom_pixel_m);
            /* Écrire les informations pour chaque panele */
            for (panel_num = 0; panel_num < me->num_panels; panel_num++) {
                fprintf(fp_don, "Panel: %d\n", panel_num + 1);
                fprintf(fp_don, "number of nodes around: %d\n", me->panels[panel_num].num_points);
                fprintf(fp_don, "nodes of the contour no x y z U V type and following type:\n");

                /* Écrire les informations de chaque point du panele */
                for (node_num = 0; node_num < me->panels[panel_num].num_points; node_num++) {
                    pt_idx = me->panels[panel_num].points[node_num];
                    fprintf(fp_don, "%d    %f    %f    %f    %f    %f    %d    %d\n",
                            node_num + 1,
                            (double)(me->points[pt_idx].x/me->zoom_pixel_m),
                            (double)(me->points[pt_idx].y/me->zoom_pixel_m),
                            (double)(me->points[pt_idx].z/me->zoom_pixel_m),
                            me->panels[panel_num].don_uv_loaded ?
                                me->panels[panel_num].don_u[node_num] : me->points[pt_idx].u,
                            me->panels[panel_num].don_uv_loaded ?
                                me->panels[panel_num].don_v[node_num] : me->points[pt_idx].v,
                            me->points[pt_idx].type,
                            me->panels[panel_num].edge_types[node_num]);
                }

                /* Écrire les paramètres physiques du panneau */
                fprintf(fp_don, "Traction stiffness (N):\t\t\t%.6f\n", me->panels[panel_num].T_stiffness);
                fprintf(fp_don, "Compression stiffness (N):\t\t%.6f\n", me->panels[panel_num].C_stiffness);
                fprintf(fp_don, "Mesh opening stiffness (N.m/rad):\t%.6f\n", me->panels[panel_num].MOS);
                fprintf(fp_don, "Unstretched length (m):\t\t\t%.6f\n", me->panels[panel_num].length);
                fprintf(fp_don, "Volumic mass (kg/m3):\t\t\t%.6f\n", me->panels[panel_num].vol_mass);
                fprintf(fp_don, "Hydrodynamic diameter (m):\t\t%.6f\n", me->panels[panel_num].diameter);
                fprintf(fp_don, "Knot size (m):\t\t\t\t%.6f\n", me->panels[panel_num].knot_size);
                fprintf(fp_don, "Normal Cd:\t\t\t\t%.6f\n", me->panels[panel_num].cd);
                fprintf(fp_don, "Tangential Cd:\t\t\t\t%.6f\n", me->panels[panel_num].f);
                fprintf(fp_don, "Meshing step (m):\t\t\t%.6f\n", me->panels[panel_num].meshing_step);
                fprintf(fp_don, "Type of internal nodes:\t\t\t%d\n", me->panels[panel_num].type);
                fprintf(fp_don, "Meshing type:\t\t\t\t%d\n\n", me->panels[panel_num].meshing_type);
            }

            /* Écrire les informations sur les panneaux hexagonaux et les câbles */
            fprintf(fp_don, "hexagonal panels number: 0\n\n");
            fprintf(fp_don, "Cables number: %d\n\n", me->num_cables);
            for (i = 0; i < me->num_cables; i++) {
                int p1_idx = me->cables[i].p1;
                int p2_idx = me->cables[i].p2;
                fprintf(fp_don, "Cable: %d\n", i + 1);
                fprintf(fp_don, "Extremities no x y z type:\n");
                fprintf(fp_don, "1  %f  %f  %f  %d\n",
                        (double)(me->points[p1_idx].x/me->zoom_pixel_m),
                        (double)(me->points[p1_idx].y/me->zoom_pixel_m),
                        (double)(me->points[p1_idx].z/me->zoom_pixel_m), me->points[p1_idx].type);
                fprintf(fp_don, "2  %f  %f  %f  %d\n",
                        (double)(me->points[p2_idx].x/me->zoom_pixel_m),
                        (double)(me->points[p2_idx].y/me->zoom_pixel_m),
                        (double)(me->points[p2_idx].z/me->zoom_pixel_m), me->points[p2_idx].type);
                fprintf(fp_don, "Traction stiffness (N):\t\t%.6f\n", me->cables[i].T_stiffness);
                fprintf(fp_don, "Compression stiffness (N):\t%.6f\n", me->cables[i].C_stiffness);
                fprintf(fp_don, "Unstretched length (m):\t\t%.6f\n", me->cables[i].length);
                fprintf(fp_don, "Volumic mass (kg/m3):\t\t%.6f\n", me->cables[i].vol_mass);
                fprintf(fp_don, "Hydrodynamic diameter (m):\t%.6f\n", me->cables[i].diameter);
                fprintf(fp_don, "Normal Cd:\t\t\t%.6f\n", me->cables[i].cd);
                fprintf(fp_don, "Tangential Cd:\t\t%.6f\n", me->cables[i].f);
                fprintf(fp_don, "Bars number:\t\t\t%d\n", me->cables[i].bars_number);
                fprintf(fp_don, "Type of internal nodes:\t\t%d\n\n", me->cables[i].type);
            }

                        /* Calculer le nombre d'interconnections (composantes connexes) */
            int num_interconnections = 0;
            if (me->num_links > 0) {
                int (*adjacency)[MAX_POINTS] = calloc(MAX_POINTS, sizeof(int[MAX_POINTS]));
                int *visited = calloc(MAX_POINTS, sizeof(int));
                int (*components)[MAX_POINTS] = calloc(MAX_LINKS, sizeof(int[MAX_POINTS]));
                int comp_sizes[MAX_LINKS] = {0};

                if (!adjacency || !visited || !components) {
                    printf("Error: memory allocation failed in .don file generation\n");
                    if (adjacency) free(adjacency);
                    if (visited) free(visited);
                    if (components) free(components);
                    goto skip_don_interconnections;
                }

                /* Construire la matrice d'adjacence */
                for (i = 0; i < me->num_links; i++) {
                    int p1 = me->links[i].p1;
                    int p2 = me->links[i].p2;
                    adjacency[p1][p2] = 1;
                    adjacency[p2][p1] = 1;
                }

                /* Trouver les composantes connexes avec DFS */
                for (i = 0; i < me->num_points; i++) {
                    if (me->points[i].used && !visited[i]) {
                        int has_link = 0;
                        /* Vérifier si ce nœud a au moins un lien */
                        for (j = 0; j < me->num_points; j++) {
                            if (adjacency[i][j]) {
                                has_link = 1;
                                break;
                            }
                        }

                        if (has_link) {
                            comp_sizes[num_interconnections] = 0;
                            dfs_interconnection(i, visited, adjacency, components[num_interconnections],
                                              &comp_sizes[num_interconnections], me->num_points);
                            num_interconnections++;
                        }
                    }
                }

                /* Libérer la mémoire */
                free(adjacency);
                free(visited);
                free(components);
            }

skip_don_interconnections:
            /* Écrire les informations sur les câbles coulissants et les liens */
            if (me->don_sliding_cables != NULL)
                fputs(me->don_sliding_cables, fp_don);
            else
                fprintf(fp_don, "Sliding cables number: 0\n\n");
            fprintf(fp_don, "links number: %d\n", num_interconnections);

            /* Écrire les détails de chaque interconnexion */
            if (num_interconnections > 0) {
                int (*adjacency)[MAX_POINTS] = calloc(MAX_POINTS, sizeof(int[MAX_POINTS]));
                int *visited = calloc(MAX_POINTS, sizeof(int));
                int (*components)[MAX_POINTS] = calloc(MAX_LINKS, sizeof(int[MAX_POINTS]));
                int comp_sizes[MAX_LINKS] = {0};
                int interco_num = 0;

                if (!adjacency || !visited || !components) {
                    printf("Error: memory allocation failed in .don interconnection details\n");
                    if (adjacency) free(adjacency);
                    if (visited) free(visited);
                    if (components) free(components);
                    goto skip_don_details;
                }

                /* Reconstruire la matrice d'adjacence et les composantes */
                for (i = 0; i < me->num_links; i++) {
                    int p1 = me->links[i].p1;
                    int p2 = me->links[i].p2;
                    adjacency[p1][p2] = 1;
                    adjacency[p2][p1] = 1;
                }

                for (i = 0; i < me->num_points; i++) {
                    if (me->points[i].used && !visited[i]) {
                        int has_link = 0;
                        for (j = 0; j < me->num_points; j++) {
                            if (adjacency[i][j]) {
                                has_link = 1;
                                break;
                            }
                        }

                        if (has_link) {
                            comp_sizes[interco_num] = 0;
                            dfs_interconnection(i, visited, adjacency, components[interco_num],
                                              &comp_sizes[interco_num], me->num_points);

                            /* Écrire les détails de cette interconnexion */
                            fprintf(fp_don, "nb_pt :%d    ", comp_sizes[interco_num]);

                            /* Pour chaque point de l'interconnexion */
                            for (j = 0; j < comp_sizes[interco_num]; j++) {
                                int pt_idx = components[interco_num][j];

                                /* Chercher le point dans les cables */
                                int seg_num, found_in_cable = 0;
                                for (seg_num = 0; seg_num < me->num_cables; seg_num++) {
                                    if (me->cables[seg_num].p1 == pt_idx) {
                                        fprintf(fp_don, "el: %d    nd: 1    ", seg_num + 1);
                                        found_in_cable = 1;
                                        break;
                                    } else if (me->cables[seg_num].p2 == pt_idx) {
                                        fprintf(fp_don, "el: %d    nd: 2    ", seg_num + 1);
                                        found_in_cable = 1;
                                        break;
                                    }
                                }

                                /* Si pas trouvé dans les cables, chercher dans les paneles */
                                if (!found_in_cable) {
                                    int poly_num, node_num;
                                    for (poly_num = 0; poly_num < me->num_panels; poly_num++) {
                                        for (node_num = 0; node_num < me->panels[poly_num].num_points; node_num++) {
                                            if (me->panels[poly_num].points[node_num] == pt_idx) {
                                                fprintf(fp_don, "pa: %d    nd: %d    ", poly_num + 1, node_num + 1);
                                                goto next_point;
                                            }
                                        }
                                    }
                                }
                                next_point:;
                            }

                            fprintf(fp_don, "\n");
                            interco_num++;
                        }
                    }
                }

                /* Libérer la mémoire */
                free(adjacency);
                free(visited);
                free(components);
            }

skip_don_details:
            /* Écrire l'ordre de maillage */
            fprintf(fp_don, "\nMeshing order:\n");

            /* Écrire tous les paneles */
            for (i = 0; i < me->num_panels; i++) {
                fprintf(fp_don, "pa:    %d  ", i + 1);
            }
            if (me->num_panels > 0) {
                fprintf(fp_don, "\n");
            }

            /* Écrire tous les cables */
            for (i = 0; i < me->num_cables; i++) {
                fprintf(fp_don, "el:    %d  ", i + 1);
            }
            if (me->num_cables > 0) {
                fprintf(fp_don, "\n");
            }

            /* Calculer le nombre maximum de types de nœuds */
            int max_node_type = 0;
            for (i = 0; i < me->num_points; i++) {
                if (me->points[i].used && me->points[i].type > max_node_type) {
                    max_node_type = me->points[i].type;
                }
            }

            /* Garder les définitions chargées, en actualisant le compteur
             * lorsque de nouveaux types de nœuds ont été utilisés. */
            if (me->don_node_types != NULL) {
                const char *line = me->don_node_types;
                int declared_node_types = 0;
                while (*line) {
                    const char *line_end = strchr(line, '\n');
                    size_t line_len = line_end ? (size_t)(line_end - line) : strlen(line);
                    char line_copy[256];
                    size_t copy_len = line_len < sizeof(line_copy) - 1 ? line_len : sizeof(line_copy) - 1;
                    memcpy(line_copy, line, copy_len);
                    line_copy[copy_len] = '\0';
                    if (strstr(line_copy, "Number of types of nodes") != NULL) {
                        int parsed_count;
                        const char *colon = strchr(line_copy, ':');
                        if (colon != NULL && sscanf(colon + 1, "%d", &parsed_count) == 1)
                            declared_node_types = parsed_count;
                        fprintf(fp_don, "Number of types of nodes: %d", max_node_type > declared_node_types ? max_node_type : declared_node_types);
                    } else {
                        fwrite(line, 1, line_len, fp_don);
                    }
                    if (line_end) fputc('\n', fp_don);
                    line = line_end ? line_end + 1 : line + line_len;
                }

                /* Ajouter des définitions par défaut pour les nouveaux types. */
                for (i = declared_node_types + 1; i <= max_node_type; i++) {
                    fprintf(fp_don, "\nNo du type:\t\t\t%d\n", i);
                    fprintf(fp_don, "Mass X,Y,Z (kg):\t\t0.000000  0.000000  0.000000\n");
                    fprintf(fp_don, "Added mass X,Y,Z (kg):\t0.000000  0.000000  0.000000\n");
                    fprintf(fp_don, "Length X,Y,Z (m):\t\t0.000000  0.000000  0.000000\n");
                    fprintf(fp_don, "Drag coefficient X,Y,Z:\t1.200000  1.200000  1.200000\n");
                    fprintf(fp_don, "External forces X,Y,Z (N):\t0.000000  0.000000  0.000000\n");
                    fprintf(fp_don, "Displacement X,Y,Z:\t\t1  1  1\n");
                    fprintf(fp_don, "Limits X,Y,Z (m):\t\t0.000000  0.000000  0.000000\n");
                    fprintf(fp_don, "Limits sens X,Y,Z:\t\t0  0  0\n");
                    fprintf(fp_don, "Symetry X,Y,Z:\t\t0  0  0\n\n");
                }
            } else {
            /* Valeurs initiales pour une structure créée dans Gengis. */
            fprintf(fp_don, "\nNumber of types of nodes: %d\n\n", max_node_type);

            /* Écrire les informations pour chaque type de nœud */
            for (i = 1; i <= max_node_type; i++) {
                fprintf(fp_don, "No du type:			%d\n", i);
                fprintf(fp_don, "Mass X,Y,Z (kg):		0.000000  0.000000  0.000000\n");
                fprintf(fp_don, "Added mass X,Y,Z (kg):		0.000000  0.000000  0.000000\n");
                fprintf(fp_don, "Length X,Y,Z (m):		0.000000  0.000000  0.000000\n");
                fprintf(fp_don, "Drag coefficient X,Y,Z:		1.200000  1.200000  1.200000\n");
                fprintf(fp_don, "External forces X,Y,Z (N):	0.000000  0.000000  0.000000\n");
                fprintf(fp_don, "Displacement X,Y,Z:		1  1  1\n");
                fprintf(fp_don, "Limits X,Y,Z (m):		0.000000  0.000000  0.000000\n");
                fprintf(fp_don, "Limits sens X,Y,Z:		0  0  0\n");
                fprintf(fp_don, "Symetry X,Y,Z:			0  0  0\n\n");
            }

            }

            /* Garder les réglages de simulation du .don chargé, s'ils existent. */
            if (me->don_environment != NULL) {
                fputs(me->don_environment, fp_don);
            } else {
            /* Valeurs initiales pour une structure créée sans fichier .don. */
            fprintf(fp_don, "NUMERIC ENVIRONMENT\n");
            fprintf(fp_don, "Divisor (s):						0.000050\n");
            fprintf(fp_don, "Convergence threshold (N):				0.0100000\n");
            fprintf(fp_don, "Displacement limit for each iteration (m):		10.000000\n");
            fprintf(fp_don, "Maximal number of iterations:				10000\n");
            fprintf(fp_don, "\n");

            fprintf(fp_don, "DYNAMIC\n");
            fprintf(fp_don, "Dynamic: Time step (s):					0.100000\n");
            fprintf(fp_don, "Dynamic: Record time step (s):				0.200000\n");
            fprintf(fp_don, "Dynamic: Beginning time of record (s):			0.000000\n");
            fprintf(fp_don, "Dynamic: End time of record and calculation (s):	0.000000\n");
            fprintf(fp_don, "\n");

            fprintf(fp_don, "METEO/OCEANIC ENVIRONMENT\n");
            fprintf(fp_don, "Current direction (deg):				0.000000\n");
            fprintf(fp_don, "Current speed (m/s):					2.058000\n");
            fprintf(fp_don, "Wave period (s):					10.000000\n");
            fprintf(fp_don, "Wave height (m):					0.000000\n");
            fprintf(fp_don, "Wave direction relatively X (deg):			0.000000\n");
            fprintf(fp_don, "Depth (m):						2000.000000\n");
            fprintf(fp_don, "\n");

            fprintf(fp_don, "CATCH DESCRIPTION\n");
            fprintf(fp_don, "Volume (m3):						0.000000\n");
            fprintf(fp_don, "Accuracy on this volume:				0.000010\n");
            fprintf(fp_don, "Drag coefficient on this volume:			1.000000\n");
            fprintf(fp_don, "\n");

            fprintf(fp_don, "BOTTOM SEA ENVIRONMENT\n");
            fprintf(fp_don, "Wearing coefficient on the bottom:			0.500000\n");
            fprintf(fp_don, "Stiffness of the insertion in the sea bottom (N/m):	5000000.000000\n");
            fprintf(fp_don, "\n");

            fprintf(fp_don, "TEXT OUTPUT\n");
            fprintf(fp_don, "Distances number:		0\n");
            fprintf(fp_don, "Forces number:			0\n");
            fprintf(fp_don, "Tensions number:		0\n");
            fprintf(fp_don, "Sliding tensions number:	0\n");
            fprintf(fp_don, "Positions number:		0\n");
            fprintf(fp_don, "\n");
            
            fprintf(fp_don, "Structure forces display:	1\n");
            fprintf(fp_don, "Catch diameter display:		1\n");
            fprintf(fp_don, "Catch thickness display:	1\n");
            fprintf(fp_don, "Catch volume display:		1\n");
            fprintf(fp_don, "Filtrated surface display:	1\n");
            fprintf(fp_don, "Speed display:			1\n");
            fprintf(fp_don, "\n");

            fprintf(fp_don, "input Auto_convergence\n");
            fprintf(fp_don, "input convergence_parameters 1 10 100000000000\n");
            fprintf(fp_don, "input link 0.5\n");
            }

            fclose(fp_don);
            printf("DON file saved: %s\n", don_filename);
        } else {
            printf("Warning: could not create DON file %s\n", don_filename);
        }
    }

    /* Sauvegarder le nom du fichier sauvegardé */
    strncpy(me->current_filename, filename, sizeof(me->current_filename) - 1);
    me->current_filename[sizeof(me->current_filename) - 1] = '\0';

    printf("File saved: %s\n", filename);

    /* Libérer la mémoire allouée par GetString */
    free(filename);
}

#define MAX_DON_CABLE_IDS 2048

static int don_contains_ci(const char *text, const char *needle)
{
    size_t needle_len = strlen(needle);
    const char *p;
    for (p = text; *p; p++)
        if (strncasecmp(p, needle, needle_len) == 0) return TRUE;
    return FALSE;
}

static int don_read_colon_int(const char *line, int *value)
{
    const char *colon = strchr(line, ':');
    return colon != NULL && sscanf(colon + 1, "%d", value) == 1;
}

static int don_read_colon_double(const char *line, double *value)
{
    const char *colon = strchr(line, ':');
    return colon != NULL && sscanf(colon + 1, "%lf", value) == 1;
}

static char *don_capture_environment(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    char line[8192];
    long section_start = -1, file_size;
    char *contents;

    if (!fp) return NULL;
    while (1) {
        long line_start = ftell(fp);
        if (!fgets(line, sizeof(line), fp)) break;
        if (don_contains_ci(line, "NUMERIC ENVIRONMENT")) {
            section_start = line_start;
            break;
        }
    }
    if (section_start < 0 || fseek(fp, 0, SEEK_END) != 0 ||
        (file_size = ftell(fp)) < section_start ||
        fseek(fp, section_start, SEEK_SET) != 0) {
        fclose(fp);
        return NULL;
    }
    contents = malloc((size_t)(file_size - section_start) + 1);
    if (!contents) {
        fclose(fp);
        return NULL;
    }
    if (fread(contents, 1, (size_t)(file_size - section_start), fp) !=
        (size_t)(file_size - section_start)) {
        free(contents);
        fclose(fp);
        return NULL;
    }
    contents[file_size - section_start] = '\0';
    fclose(fp);
    return contents;
}

static char *don_capture_sliding_cables(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    char line[8192];
    long section_start = -1, section_end = -1;
    char *contents;
    size_t section_size;

    if (!fp) return NULL;
    while (1) {
        long line_start = ftell(fp);
        if (!fgets(line, sizeof(line), fp)) break;
        if (section_start < 0 && don_contains_ci(line, "Sliding cables number"))
            section_start = line_start;
        else if (section_start >= 0 && don_contains_ci(line, "links number")) {
            section_end = line_start;
            break;
        }
    }
    if (section_start < 0) {
        fclose(fp);
        return NULL;
    }
    if (section_end < 0) {
        if (fseek(fp, 0, SEEK_END) != 0 || (section_end = ftell(fp)) < section_start) {
            fclose(fp);
            return NULL;
        }
    }
    section_size = (size_t)(section_end - section_start);
    contents = malloc(section_size + 1);
    if (!contents || fseek(fp, section_start, SEEK_SET) != 0 ||
        fread(contents, 1, section_size, fp) != section_size) {
        free(contents);
        fclose(fp);
        return NULL;
    }
    contents[section_size] = '\0';
    fclose(fp);
    return contents;
}

static char *don_capture_node_types(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    char line[8192];
    long section_start = -1, section_end = -1;
    char *contents;
    size_t section_size;

    if (!fp) return NULL;
    while (1) {
        long line_start = ftell(fp);
        if (!fgets(line, sizeof(line), fp)) break;
        if (section_start < 0 && don_contains_ci(line, "Number of types of nodes"))
            section_start = line_start;
        else if (section_start >= 0 && don_contains_ci(line, "NUMERIC ENVIRONMENT")) {
            section_end = line_start;
            break;
        }
    }
    if (section_start < 0 || section_end < section_start) {
        fclose(fp);
        return NULL;
    }
    section_size = (size_t)(section_end - section_start);
    contents = malloc(section_size + 1);
    if (!contents || fseek(fp, section_start, SEEK_SET) != 0 ||
        fread(contents, 1, section_size, fp) != section_size) {
        free(contents);
        fclose(fp);
        return NULL;
    }
    contents[section_size] = '\0';
    fclose(fp);
    return contents;
}

static int don_number_from_token(const char *token, int *value)
{
    const char *p = token;
    char *end;
    long parsed;
    while (*p && !isdigit((unsigned char)*p) && *p != '-') p++;
    if (!*p) return FALSE;
    parsed = strtol(p, &end, 10);
    if (end == p || parsed < -2147483647L - 1 || parsed > 2147483647L) return FALSE;
    *value = (int)parsed;
    return TRUE;
}

static int don_next_integer(char **saveptr, int *value)
{
    char *token = strtok_r(NULL, " \t\r\n", saveptr);
    while (token != NULL) {
        if (don_number_from_token(token, value)) return TRUE;
        token = strtok_r(NULL, " \t\r\n", saveptr);
    }
    return FALSE;
}

static int don_find_or_add_point(MyProgram *me, double x, double y, double z,
                                double u, double v, int type)
{
    int i;
    int px = (int)lrint(x * me->zoom_pixel_m);
    int py = (int)lrint(y * me->zoom_pixel_m);
    int pz = (int)lrint(z * me->zoom_pixel_m);

    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].x == px &&
            me->points[i].y == py && me->points[i].z == pz)
            return i;
    }
    if (me->num_points >= MAX_POINTS) return -1;

    i = me->num_points++;
    me->points[i].x = px;
    me->points[i].y = py;
    me->points[i].z = pz;
    me->points[i].u = u;
    me->points[i].v = v;
    me->points[i].type = type > 0 ? type : 1;
    me->points[i].used = TRUE;
    me->points[i].selected = FALSE;
    return i;
}

static int don_resolve_node(char kind, int entity, int node,
                            int panel_map[MAX_PANELS],
                            int panel_nodes[MAX_PANELS][50],
                            int cable_nodes[MAX_DON_CABLE_IDS][2])
{
    if (entity < 1 || node < 1) return -1;
    if ((kind == 'p' || kind == 'P') && entity <= MAX_PANELS && node <= 50) {
        int panel_idx = panel_map[entity - 1];
        if (panel_idx >= 0) return panel_nodes[entity - 1][node - 1];
    } else if ((kind == 'e' || kind == 'E') &&
               entity < MAX_DON_CABLE_IDS && node <= 2) {
        return cable_nodes[entity][node - 1];
    }
    return -1;
}

static int don_parse_interconnection(char *line, int panel_map[MAX_PANELS],
                                     int panel_nodes[MAX_PANELS][50],
                                     int cable_nodes[MAX_DON_CABLE_IDS][2],
                                     int *points, int capacity)
{
    char *saveptr = NULL;
    char *token = strtok_r(line, " \t\r\n", &saveptr);
    int node_count = -1, count = 0;

    while (token != NULL && !don_contains_ci(token, "nb_pt"))
        token = strtok_r(NULL, " \t\r\n", &saveptr);
    if (token == NULL) return 0;
    if (!don_number_from_token(token, &node_count) &&
        !don_next_integer(&saveptr, &node_count)) return 0;

    while (count < node_count && count < capacity) {
        char kind;
        int entity, node, point_idx;
        token = strtok_r(NULL, " \t\r\n", &saveptr);
        while (token != NULL &&
               !((token[0] == 'p' || token[0] == 'P' || token[0] == 'e' || token[0] == 'E') &&
                 strchr(token, ':') != NULL))
            token = strtok_r(NULL, " \t\r\n", &saveptr);
        if (token == NULL) break;
        kind = (char)tolower((unsigned char)token[0]);
        if (!don_number_from_token(token, &entity) &&
            !don_next_integer(&saveptr, &entity)) break;

        token = strtok_r(NULL, " \t\r\n", &saveptr);
        while (token != NULL && !don_contains_ci(token, "nd"))
            token = strtok_r(NULL, " \t\r\n", &saveptr);
        if (token == NULL) break;
        if (!don_number_from_token(token, &node) &&
            !don_next_integer(&saveptr, &node)) break;

        point_idx = don_resolve_node(kind, entity, node, panel_map,
                                     panel_nodes, cable_nodes);
        if (point_idx >= 0) points[count++] = point_idx;
    }
    return count;
}

static int load_don_file(const char *filename, MyProgram *me)
{
    FILE *fp = fopen(filename, "r");
    char line[8192];
    int panel_map[MAX_PANELS];
    int panel_nodes[MAX_PANELS][50];
    int cable_nodes[MAX_DON_CABLE_IDS][2];
    int current_panel = -1, current_cable = -1;
    int i, j, imported_panels = 0, imported_cables = 0;
    int imported_link_groups = 0, truncated = FALSE;

    if (!fp) {
        printf("Error: cannot open file %s\n", filename);
        return FALSE;
    }

    free(me->don_environment);
    me->don_environment = don_capture_environment(filename);
    free(me->don_sliding_cables);
    me->don_sliding_cables = don_capture_sliding_cables(filename);
    free(me->don_node_types);
    me->don_node_types = don_capture_node_types(filename);

    me->num_points = me->num_panels = me->num_cables = me->num_links = 0;
    me->current_poly = -1;
    me->temp_point = -1;
    for (i = 0; i < MAX_POINTS; i++) {
        me->points[i].used = FALSE;
        me->points[i].selected = FALSE;
    }
    for (i = 0; i < MAX_PANELS; i++) {
        panel_map[i] = -1;
        for (j = 0; j < 50; j++) panel_nodes[i][j] = -1;
    }
    for (i = 0; i < MAX_DON_CABLE_IDS; i++)
        cable_nodes[i][0] = cable_nodes[i][1] = -1;

    while (fgets(line, sizeof(line), fp)) {
        int file_id;
        if (don_contains_ci(line, "design in the plane normal to axis")) {
            if (don_read_colon_int(line, &me->view_plane) &&
                (me->view_plane < 1 || me->view_plane > 3)) me->view_plane = 3;
            continue;
        }
        if (don_contains_ci(line, "hexagonal panels number")) continue;

        if (don_contains_ci(line, "Panel:") && sscanf(strchr(line, ':') + 1, "%d", &file_id) == 1) {
            int node_count = -1;
            Panel *panel = NULL;
            current_panel = -1;
            current_cable = -1;
            while (fgets(line, sizeof(line), fp)) {
                if (don_contains_ci(line, "number of nodes around")) {
                    don_read_colon_int(line, &node_count);
                    break;
                }
                if (don_contains_ci(line, "Cables number") || don_contains_ci(line, "Panel:")) break;
            }
            if (node_count < 0) continue;
            if (node_count > 50) {
                truncated = TRUE;
                node_count = 50;
            }
            if (file_id >= 1 && file_id <= MAX_PANELS && me->num_panels < MAX_PANELS) {
                current_panel = me->num_panels++;
                panel_map[file_id - 1] = current_panel;
                panel = &me->panels[current_panel];
                memset(panel, 0, sizeof(*panel));
                panel->closed = TRUE;
                panel->type = 1;
                panel->don_uv_loaded = TRUE;
                panel->T_stiffness = 25000;
                panel->C_stiffness = 1;
                panel->MOS = 0;
                panel->length = 0.4;
                panel->vol_mass = 1025;
                panel->diameter = 0.0028;
                panel->knot_size = 0;
                panel->cd = 1.2;
                panel->f = 0.08;
                panel->meshing_step = 10;
                panel->meshing_type = 2;
            } else {
                truncated = TRUE;
            }

            for (j = 0; j < node_count; j++) {
                int node_id, type = 1, edge_type = 1, fields = 0, point_idx;
                double x, y, z, u = 0.0, v = 0.0;
                do {
                    if (!fgets(line, sizeof(line), fp)) break;
                    fields = sscanf(line, "%d %lf %lf %lf %lf %lf %d %d",
                                    &node_id, &x, &y, &z, &u, &v, &type, &edge_type);
                } while (fields < 4);
                if (feof(fp) && fields < 4) break;
                if (fields < 6) {
                    switch (me->view_plane) {
                        case 1: u = y; v = z; break;
                        case 2: u = z; v = x; break;
                        default: u = x; v = y; break;
                    }
                }
                point_idx = don_find_or_add_point(me, x, y, z, u, v, type);
                if (panel != NULL && point_idx >= 0 && panel->num_points < 50) {
                    int slot = node_id >= 1 && node_id <= 50 ? node_id - 1 : j;
                    int panel_slot = panel->num_points;
                    panel->points[panel->num_points] = point_idx;
                    panel->edge_types[panel->num_points] = edge_type > 0 ? edge_type : 1;
                    panel->don_u[panel_slot] = u;
                    panel->don_v[panel_slot] = v;
                    panel->num_points++;
                    if (file_id <= MAX_PANELS) panel_nodes[file_id - 1][slot] = point_idx;
                } else if (point_idx < 0) {
                    truncated = TRUE;
                }
            }
            if (panel != NULL && panel->num_points < 3) panel->closed = FALSE;
            imported_panels++;
            continue;
        }

        if (don_contains_ci(line, "Cables number")) {
            current_panel = -1;
            current_cable = -1;
            continue;
        }
        /* Format .don utilisé notamment par cambouis1.don :
         * Ca: id D: node x y z type node x y z type Kt: ... Ty: ... */
        if (don_contains_ci(line, "Ca:")) {
            int cable_id, node_id[2], endpoint_type[2], cable_type, bars;
            double xyz[2][3], stiffness_t, stiffness_c, length;
            double vol_mass, diameter, cd, f;
            int fields;

            current_panel = -1;
            current_cable = -1;
            fields = sscanf(line,
                " Ca: %d D: %d %lf %lf %lf %d %d %lf %lf %lf %d"
                " Kt: %lf Kc: %lf L: %lf Vm: %lf D: %lf Cd: %lf f: %lf Nb: %d Ty: %d",
                &cable_id, &node_id[0], &xyz[0][0], &xyz[0][1], &xyz[0][2],
                &endpoint_type[0], &node_id[1], &xyz[1][0], &xyz[1][1],
                &xyz[1][2], &endpoint_type[1], &stiffness_t, &stiffness_c,
                &length, &vol_mass, &diameter, &cd, &f, &bars, &cable_type);
            if (fields != 20) {
                printf("Warning: could not parse cable record: %s", line);
                imported_cables++;
                continue;
            }
            if (me->num_cables >= MAX_CABLES) {
                truncated = TRUE;
                imported_cables++;
                continue;
            }

            {
                Cable *cable = &me->cables[me->num_cables];
                double uv[2][2];
                for (i = 0; i < 2; i++) {
                    switch (me->view_plane) {
                        case 1: uv[i][0] = xyz[i][1]; uv[i][1] = xyz[i][2]; break;
                        case 2: uv[i][0] = xyz[i][2]; uv[i][1] = xyz[i][0]; break;
                        default: uv[i][0] = xyz[i][0]; uv[i][1] = xyz[i][1]; break;
                    }
                }
                cable->p1 = don_find_or_add_point(me, xyz[0][0], xyz[0][1], xyz[0][2],
                                                   uv[0][0], uv[0][1], endpoint_type[0]);
                cable->p2 = don_find_or_add_point(me, xyz[1][0], xyz[1][1], xyz[1][2],
                                                   uv[1][0], uv[1][1], endpoint_type[1]);
                if (cable->p1 < 0 || cable->p2 < 0) {
                    truncated = TRUE;
                    imported_cables++;
                    continue;
                }
                cable->type = cable_type;
                cable->T_stiffness = stiffness_t;
                cable->C_stiffness = stiffness_c;
                cable->length = length;
                cable->vol_mass = vol_mass;
                cable->diameter = diameter;
                cable->cd = cd;
                cable->f = f;
                cable->bars_number = bars;
                current_cable = me->num_cables++;
                if (cable_id > 0 && cable_id < MAX_DON_CABLE_IDS) {
                    for (i = 0; i < 2; i++) {
                        int slot = node_id[i] >= 1 && node_id[i] <= 2 ? node_id[i] - 1 : i;
                        cable_nodes[cable_id][slot] = i == 0 ? cable->p1 : cable->p2;
                    }
                }
            }
            imported_cables++;
            continue;
        }
        if (don_contains_ci(line, "Cable:") && sscanf(strchr(line, ':') + 1, "%d", &file_id) == 1) {
            double xyz[2][3];
            int endpoint_type[2] = {1, 1};
            int endpoint_id[2] = {1, 2};
            int endpoints_read = 0;
            Cable *cable = NULL;
            current_panel = -1;
            current_cable = -1;
            while (endpoints_read < 2 && fgets(line, sizeof(line), fp)) {
                int id, type = 1;
                double x, y, z;
                if (sscanf(line, "%d %lf %lf %lf %d", &id, &x, &y, &z, &type) >= 4) {
                    endpoint_id[endpoints_read] = id;
                    xyz[endpoints_read][0] = x;
                    xyz[endpoints_read][1] = y;
                    xyz[endpoints_read][2] = z;
                    endpoint_type[endpoints_read] = type;
                    endpoints_read++;
                }
            }
            if (endpoints_read < 2) continue;
            if (me->num_cables < MAX_CABLES) {
                current_cable = me->num_cables++;
                cable = &me->cables[current_cable];
                {
                    double uv[2][2];
                    for (i = 0; i < 2; i++) {
                        switch (me->view_plane) {
                            case 1: uv[i][0] = xyz[i][1]; uv[i][1] = xyz[i][2]; break;
                            case 2: uv[i][0] = xyz[i][2]; uv[i][1] = xyz[i][0]; break;
                            default: uv[i][0] = xyz[i][0]; uv[i][1] = xyz[i][1]; break;
                        }
                    }
                    cable->p1 = don_find_or_add_point(me, xyz[0][0], xyz[0][1], xyz[0][2],
                                                       uv[0][0], uv[0][1], endpoint_type[0]);
                    cable->p2 = don_find_or_add_point(me, xyz[1][0], xyz[1][1], xyz[1][2],
                                                       uv[1][0], uv[1][1], endpoint_type[1]);
                }
                cable->type = 1;
                cable->T_stiffness = 62000000;
                cable->C_stiffness = 1;
                cable->length = 200;
                cable->vol_mass = 4800;
                cable->diameter = 0.026;
                cable->cd = 1.8;
                cable->f = 0.08;
                cable->bars_number = 9;
                if (cable->p1 < 0 || cable->p2 < 0) {
                    me->num_cables--;
                    current_cable = -1;
                    truncated = TRUE;
                } else {
                    if (file_id > 0 && file_id < MAX_DON_CABLE_IDS) {
                        for (i = 0; i < 2; i++) {
                            int slot = endpoint_id[i] >= 1 && endpoint_id[i] <= 2 ? endpoint_id[i] - 1 : i;
                            cable_nodes[file_id][slot] = i == 0 ? cable->p1 : cable->p2;
                        }
                    }
                }
            } else {
                truncated = TRUE;
            }
            imported_cables++;
            continue;
        }

        /* Format compact historique : E : id D : n1 x1 y1 z1 type1 n2 x2 y2 z2 type2 */
        if (don_contains_ci(line, "E :")) {
            int element_id, endpoint_id[2], endpoint_type[2];
            double xyz[2][3];
            int fields = sscanf(line, " E : %d D : %d %lf %lf %lf %d %d %lf %lf %lf %d",
                                &element_id, &endpoint_id[0],
                                &xyz[0][0], &xyz[0][1], &xyz[0][2], &endpoint_type[0],
                                &endpoint_id[1], &xyz[1][0], &xyz[1][1], &xyz[1][2],
                                &endpoint_type[1]);
            if (fields == 11) {
                current_panel = -1;
                current_cable = -1;
                if (me->num_cables < MAX_CABLES) {
                    Cable *cable = &me->cables[me->num_cables];
                    double uv[2][2];
                    for (i = 0; i < 2; i++) {
                        switch (me->view_plane) {
                            case 1: uv[i][0] = xyz[i][1]; uv[i][1] = xyz[i][2]; break;
                            case 2: uv[i][0] = xyz[i][2]; uv[i][1] = xyz[i][0]; break;
                            default: uv[i][0] = xyz[i][0]; uv[i][1] = xyz[i][1]; break;
                        }
                    }
                    cable->p1 = don_find_or_add_point(me, xyz[0][0], xyz[0][1], xyz[0][2],
                                                       uv[0][0], uv[0][1], endpoint_type[0]);
                    cable->p2 = don_find_or_add_point(me, xyz[1][0], xyz[1][1], xyz[1][2],
                                                       uv[1][0], uv[1][1], endpoint_type[1]);
                    cable->type = 1;
                    cable->T_stiffness = 62000000;
                    cable->C_stiffness = 1;
                    cable->length = 200;
                    cable->vol_mass = 4800;
                    cable->diameter = 0.026;
                    cable->cd = 1.8;
                    cable->f = 0.08;
                    cable->bars_number = 9;
                    if (cable->p1 >= 0 && cable->p2 >= 0) {
                        current_cable = me->num_cables++;
                        if (element_id > 0 && element_id < MAX_DON_CABLE_IDS) {
                            for (i = 0; i < 2; i++) {
                                int slot = endpoint_id[i] >= 1 && endpoint_id[i] <= 2 ?
                                           endpoint_id[i] - 1 : i;
                                cable_nodes[element_id][slot] = i == 0 ? cable->p1 : cable->p2;
                            }
                        }
                    } else {
                        truncated = TRUE;
                    }
                } else {
                    truncated = TRUE;
                }
                imported_cables++;
            }
            continue;
        }

        if (current_cable >= 0) {
            Cable *cable = &me->cables[current_cable];
            if (don_contains_ci(line, "Traction stiffness")) don_read_colon_double(line, &cable->T_stiffness);
            else if (don_contains_ci(line, "Compression stiffness")) don_read_colon_double(line, &cable->C_stiffness);
            else if (don_contains_ci(line, "Unstretched length")) don_read_colon_double(line, &cable->length);
            else if (don_contains_ci(line, "Volumic mass")) don_read_colon_double(line, &cable->vol_mass);
            else if (don_contains_ci(line, "Hydrodynamic diameter")) don_read_colon_double(line, &cable->diameter);
            else if (don_contains_ci(line, "Normal Cd")) don_read_colon_double(line, &cable->cd);
            else if (don_contains_ci(line, "Tangential Cd")) don_read_colon_double(line, &cable->f);
            else if (don_contains_ci(line, "Bars number")) don_read_colon_int(line, &cable->bars_number);
        }

        if (current_panel >= 0) {
            Panel *panel = &me->panels[current_panel];
            if (don_contains_ci(line, "Traction stiffness")) don_read_colon_double(line, &panel->T_stiffness);
            else if (don_contains_ci(line, "Compression stiffness")) don_read_colon_double(line, &panel->C_stiffness);
            else if (don_contains_ci(line, "Mesh opening stiffness")) don_read_colon_double(line, &panel->MOS);
            else if (don_contains_ci(line, "Unstretched length")) don_read_colon_double(line, &panel->length);
            else if (don_contains_ci(line, "Volumic mass")) don_read_colon_double(line, &panel->vol_mass);
            else if (don_contains_ci(line, "Hydrodynamic diameter")) don_read_colon_double(line, &panel->diameter);
            else if (don_contains_ci(line, "Knot size")) don_read_colon_double(line, &panel->knot_size);
            else if (don_contains_ci(line, "Normal Cd")) don_read_colon_double(line, &panel->cd);
            else if (don_contains_ci(line, "Tangential Cd")) don_read_colon_double(line, &panel->f);
            else if (don_contains_ci(line, "Meshing step")) don_read_colon_double(line, &panel->meshing_step);
            else if (don_contains_ci(line, "Meshing type")) don_read_colon_int(line, &panel->meshing_type);
        }

        if (don_contains_ci(line, "Type of internal nodes")) {
            int value;
            if (don_read_colon_int(line, &value) && value > 0) {
                if (current_panel >= 0) me->panels[current_panel].type = value;
                else if (current_cable >= 0) me->cables[current_cable].type = value;
            }
            continue;
        }

        if (don_contains_ci(line, "links number")) {
            int group_count = 0;
            don_read_colon_int(line, &group_count);
            current_panel = current_cable = -1;
            for (i = 0; i < group_count; i++) {
                int group_points[MAX_POINTS];
                int count, k;
                if (!fgets(line, sizeof(line), fp)) break;
                while (line[0] == '\n' || line[0] == '\r') {
                    if (!fgets(line, sizeof(line), fp)) break;
                }
                count = don_parse_interconnection(line, panel_map, panel_nodes,
                                                   cable_nodes, group_points, MAX_POINTS);
                for (k = 1; k < count; k++) {
                    if (group_points[k - 1] == group_points[k]) continue;
                    if (me->num_links < MAX_LINKS) {
                        me->links[me->num_links].p1 = group_points[k - 1];
                        me->links[me->num_links].p2 = group_points[k];
                        me->num_links++;
                    } else {
                        truncated = TRUE;
                    }
                }
                imported_link_groups++;
            }
            break;
        }
    }

    fclose(fp);
    strncpy(me->current_filename, filename, sizeof(me->current_filename) - 1);
    me->current_filename[sizeof(me->current_filename) - 1] = '\0';
    printf("File loaded: %s\n", filename);
    printf("  Points: %d, Panels: %d, Cables: %d, Links: %d (%d interconnection groups)\n",
           me->num_points, me->num_panels, me->num_cables, me->num_links,
           imported_link_groups);
    if (truncated || imported_panels > MAX_PANELS || imported_cables > MAX_CABLES)
        printf("Warning: some .don geometry exceeded Gengis capacity and was omitted\n");
    return TRUE;
}

static void fit_loaded_structure(MyProgram *me)
{
    double min_x = 0.0, max_x = 0.0, min_y = 0.0, max_y = 0.0;
    double span_x, span_y, center_x, center_y, scale_x, scale_y;
    int width = me->draw_area_width;
    int height = me->draw_area_height;
    int found = FALSE;

    if (width <= 0 || height <= 0) return;

    for (int i = 0; i < me->num_points; i++) {
        double x, y;
        if (!me->points[i].used) continue;

        switch (me->view_plane) {
            case 1: x = me->points[i].y; y = me->points[i].z; break;
            case 2: x = me->points[i].z; y = me->points[i].x; break;
            default: x = me->points[i].x; y = me->points[i].y; break;
        }

        if (!found) {
            min_x = max_x = x;
            min_y = max_y = y;
            found = TRUE;
        } else {
            if (x < min_x) min_x = x;
            if (x > max_x) max_x = x;
            if (y < min_y) min_y = y;
            if (y > max_y) max_y = y;
        }
    }

    if (!found) return;

    span_x = max_x - min_x;
    span_y = max_y - min_y;
    if (span_x < 1.0) span_x = 1.0;
    if (span_y < 1.0) span_y = 1.0;

    /* Laisser environ 10 % de marge autour de la structure. */
    scale_x = width * 0.8 / span_x;
    scale_y = height * 0.8 / span_y;
    me->zoom_factor = (float)(scale_x < scale_y ? scale_x : scale_y);

    center_x = (min_x + max_x) / 2.0;
    center_y = (min_y + max_y) / 2.0;
    me->pan_x = (int)lrint((width - 1) / 2.0 -
                           center_x * me->zoom_factor);
    me->pan_y = (int)lrint(center_y * me->zoom_factor -
                           (height - 1) / 2.0);
}

/* Fonction auxiliaire pour charger un fichier spécifique */
void load_specific_file(char *filename, MyProgram *me)
{
    FILE *fp;
    char line[256];
    int i, j, n;
    const char *extension = strrchr(filename, '.');

    if (extension != NULL && strcasecmp(extension, ".don") == 0) {
        if (load_don_file(filename, me))
            fit_loaded_structure(me);
        return;
    }

    free(me->don_environment);
    me->don_environment = NULL;
    free(me->don_sliding_cables);
    me->don_sliding_cables = NULL;
    free(me->don_node_types);
    me->don_node_types = NULL;

    fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: cannot open file %s\n", filename);
        return;
    }

    /* Effacer les données actuelles */
    me->num_points = 0;
    me->num_panels = 0;
    me->num_cables = 0;
    me->num_links = 0;
    for (i = 0; i < MAX_POINTS; i++) {
        me->points[i].used = FALSE;
    }

    /* Charger le plan de vue (si présent, sinon garder la valeur actuelle) */
    if (fgets(line, sizeof(line), fp)) {
        int view_plane_val;
        if (sscanf(line, "VIEW_PLANE %d", &view_plane_val) == 1) {
            me->view_plane = view_plane_val;
            /* Lire la ligne suivante pour les POINTS */
            fgets(line, sizeof(line), fp);
        }
        /* Sinon, la ligne actuelle devrait être "POINTS ..." */
    }

    /* Charger les points */
    if (sscanf(line, "POINTS %d", &n) == 1) {
        me->num_points = n;
        for (i = 0; i < n; i++) {
            if (fgets(line, sizeof(line), fp)) {
                int type = 1; /* valeur par défaut */
                int z = 0;    /* valeur par défaut */
                double u, v;
                int num_read = sscanf(line, "%d %d %d %d %lf %lf",
                                     &me->points[i].x, &me->points[i].y, &z, &type, &u, &v);
                if (num_read >= 2) {
                    me->points[i].z = (num_read >= 3) ? z : 0;
                    me->points[i].type = (num_read >= 4) ? type : 1;
                    me->points[i].used = TRUE;
                    me->points[i].selected = FALSE;
                    /* Si u,v sont présents, les utiliser, sinon défaut selon plan de vue */
                    if (num_read >= 6) {
                        me->points[i].u = u;
                        me->points[i].v = v;
                    } else {
                        /* Initialiser u,v selon le plan de vue */
                        switch (me->view_plane) {
                            case 1:  /* Normal=X : u=Y, v=Z */
                                me->points[i].u = (double)me->points[i].y;
                                me->points[i].v = (double)me->points[i].z;
                                break;
                            case 2:  /* Normal=Y : u=Z, v=X */
                                me->points[i].u = (double)me->points[i].z;
                                me->points[i].v = (double)me->points[i].x;
                                break;
                            case 3:  /* Normal=Z : u=X, v=Y */
                            default:
                                me->points[i].u = (double)me->points[i].x;
                                me->points[i].v = (double)me->points[i].y;
                                break;
                        }
                    }
                }
            }
        }
    }

    /* Charger les paneles */
    if (fgets(line, sizeof(line), fp) && sscanf(line, "PANELS %d", &n) == 1) {
        me->num_panels = n;
        for (i = 0; i < n; i++) {
            if (fgets(line, sizeof(line), fp)) {
                char *ptr = line;
                int num_pts, closed, poly_type = 1;  /* type par défaut = 1 */
                int k;

                /* Essayer de lire avec le type (nouveau format) */
                if (sscanf(ptr, "%d %d %d", &num_pts, &closed, &poly_type) >= 2) {
                    me->panels[i].num_points = num_pts;
                    me->panels[i].closed = closed;
                    me->panels[i].type = poly_type;
                    me->panels[i].don_uv_loaded = FALSE;
                }

                /* Avancer le pointeur après les trois premiers entiers */
                ptr = strchr(ptr, ' ');
                if (ptr) ptr = strchr(ptr+1, ' ');
                if (ptr) ptr = strchr(ptr+1, ' ');

                /* Lire les indices des points (numérotation à partir de 1 dans le fichier) */
                for (j = 0; j < num_pts && ptr; j++) {
                    int pt_idx;
                    sscanf(ptr, "%d", &pt_idx);
                    me->panels[i].points[j] = pt_idx - 1;
                    ptr = strchr(ptr+1, ' ');
                }

                /* Lire les types des côtés (si présents, sinon défaut = 1) */
                for (k = 0; k < num_pts; k++) {
                    if (ptr) {
                        int edge_type;
                        sscanf(ptr, "%d", &edge_type);
                        me->panels[i].edge_types[k] = edge_type;
                        ptr = strchr(ptr+1, ' ');
                    } else {
                        me->panels[i].edge_types[k] = 1;  /* défaut */
                    }
                }
            }
        }
    }

    /* Charger les cables */
    if (fgets(line, sizeof(line), fp) && sscanf(line, "CABLES %d", &n) == 1) {
        me->num_cables = n;
        for (i = 0; i < n; i++) {
            if (fgets(line, sizeof(line), fp)) {
                int p1, p2, seg_type = 1;  /* type par défaut = 1 */
                /* Essayer de lire avec le type (nouveau format), sinon ancien format */
                /* Numérotation à partir de 1 dans le fichier */
                if (sscanf(line, "%d %d %d", &p1, &p2, &seg_type) >= 2) {
                    me->cables[i].p1 = p1 - 1;
                    me->cables[i].p2 = p2 - 1;
                    me->cables[i].type = seg_type;
                    me->cables[i].T_stiffness = 62000000;
                    me->cables[i].C_stiffness = 1;
                    me->cables[i].length = 200;
                    me->cables[i].vol_mass = 4800;
                    me->cables[i].diameter = 0.026;
                    me->cables[i].cd = 1.8;
                    me->cables[i].f = 0.08;
                    me->cables[i].bars_number = 9;
                }
            }
        }
    }

    /* Charger les interconnections (nouveau format) ou les liens (ancien format) */
    if (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "INTERCONNECTIONS %d", &n) == 1) {
            /* Nouveau format: INTERCONNECTIONS (numérotation à partir de 1 dans le fichier) */
            me->num_links = 0;
            for (i = 0; i < n; i++) {
                if (fgets(line, sizeof(line), fp)) {
                    char *ptr = line;
                    int num_nodes, nodes[MAX_POINTS];
                    int k;

                    /* Lire le nombre de nœuds */
                    sscanf(ptr, "%d", &num_nodes);
                    ptr = strchr(ptr, ' ');

                    /* Lire tous les nœuds de cette interconnection */
                    for (j = 0; j < num_nodes && ptr; j++) {
                        sscanf(ptr, "%d", &nodes[j]);
                        nodes[j]--;  /* Convertir de 1-based à 0-based */
                        ptr = strchr(ptr+1, ' ');
                    }

                    /* Reconstruire les liens entre nœuds consécutifs */
                    for (k = 0; k < num_nodes - 1; k++) {
                        if (me->num_links < MAX_LINKS) {
                            me->links[me->num_links].p1 = nodes[k];
                            me->links[me->num_links].p2 = nodes[k+1];
                            me->num_links++;
                        }
                    }
                }
            }
        } else if (sscanf(line, "LINKS %d", &n) == 1) {
            /* Ancien format: LINKS (compatibilité) - numérotation à partir de 1 dans le fichier */
            me->num_links = n;
            for (i = 0; i < n; i++) {
                if (fgets(line, sizeof(line), fp)) {
                    int p1, p2;
                    sscanf(line, "%d %d", &p1, &p2);
                    me->links[i].p1 = p1 - 1;
                    me->links[i].p2 = p2 - 1;
                }
            }
        }
    }

    fclose(fp);

    /* Sauvegarder le nom du fichier chargé */
    strncpy(me->current_filename, filename, sizeof(me->current_filename) - 1);
    me->current_filename[sizeof(me->current_filename) - 1] = '\0';

    printf("File loaded: %s\n", filename);
    printf("  Points: %d, Panels: %d, Cables: %d, Links: %d\n",
           me->num_points, me->num_panels, me->num_cables, me->num_links);
           
    fit_loaded_structure(me);
    
    /* Redessiner */
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void load_file(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *filename;
    DIR *dir;
    struct dirent *entry;
    char prompt[1024];
    char file_list[768];

    /* Scanner le répertoire pour les files .dat */
    file_list[0] = '\0';
    dir = opendir(".");
    if (dir) {
        strcat(file_list, "Available files:\n");
        while ((entry = readdir(dir)) != NULL) {
            if (strstr(entry->d_name, ".dat") != NULL) {
                if (strlen(file_list) < 700) {  /* Éviter débordement */
                    strcat(file_list, "  - ");
                    strcat(file_list, entry->d_name);
                    strcat(file_list, "\n");
                }
            }
        }
        closedir(dir);
    }

    /* Créer le prompt avec la liste */
    if (strlen(file_list) > 0) {
        snprintf(prompt, sizeof(prompt), "%s\nFilename to load:", file_list);
    } else {
        snprintf(prompt, sizeof(prompt), "Filename to load:");
    }

    filename = GetString(prompt, me->current_filename);
    if (!filename) {
        printf("Load cancelled\n");
        return;
    }

    /* Utiliser la fonction auxiliaire pour charger le fichier */
    load_specific_file(filename, me);
    free(filename);
}

/* ===== MODE ALIGNEMENT ===== */

void mode_modify_uv(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_MODIFY_UV;
    me->current_poly = -1;
    me->temp_point = -1;
    me->selecting = FALSE;
    me->num_selected = 0;
    me->selected_poly = -1;
    me->selected_edge = -1;

    printf("Mode: Modify UV - Click on a panel edge\n");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void mode_modify_panel(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_MODIFY_PANEL;
    me->current_poly = -1;
    me->temp_point = -1;
    me->selecting = FALSE;
    me->num_selected = 0;
    me->selected_poly = -1;
    me->selected_edge = -1;

    printf("Mode: Modify UV - Click on a panel edge\n");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void mode_modify_z(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_MODIFY_Z;
    me->current_poly = -1;
    me->temp_point = -1;
    me->selecting = FALSE;
    me->num_selected = 0;
    me->selected_poly = -1;
    me->selected_edge = -1;

    printf("Mode: Modify Z - Click on a point\n");

        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void mode_align(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    me->current_mode = MODE_ALIGN;
    me->current_poly = -1;
    me->temp_point = -1;
    me->selecting = FALSE;
    me->num_selected = 0;

    /* Désélectionner tous les points */
    int i;
    for (i = 0; i < me->num_points; i++) {
        me->points[i].selected = FALSE;
    }
    
    printf("Mode: Alignment\n");
    printf("Draw a rectangle to select points\n");
    
    /* Redessiner pour enlever les sélections */
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

/* ===== CALLBACKS POUR L'ALIGNEMENT ===== */

void align_create_links(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    int i, previous = -1, created = 0;
    (void)w;

    if (me->num_selected < 2) {
        printf("Select at least two points to create links\n");
        return;
    }

    if (me->num_links >= MAX_LINKS) {
        printf("Maximum number of links reached\n");
        return;
    }

    save_state(me);
    for (i = 0; i < me->num_points; i++) {
        if (!me->points[i].used || !me->points[i].selected) {
            continue;
        }

        if (previous >= 0) {
            if (me->num_links >= MAX_LINKS) {
                printf("Maximum number of links reached; created %d link(s)\n", created);
                return;
            }
            me->links[me->num_links].p1 = previous;
            me->links[me->num_links].p2 = i;
            me->num_links++;
            created++;
        }
        previous = i;
    }

    printf("Created %d link(s) between selected points in point order\n", created);
}

void align_modify_x(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *value_str;
    char prompt[256];
    int new_x, i;
    double sum = 0.0, mean = 0.0, variance = 0.0, stddev = 0.0;

    if (me->num_selected == 0) {
        printf("No point selected\n");
        return;
    }

    /* Sauvegarder l'état pour undo */
    save_state(me);

    /* Calculer la moyenne */
    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            sum += me->points[i].x;
        }
    }
    mean = sum / me->num_selected;

    /* Calculer l'écart-type */
    sum = 0.0;
    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            double diff = me->points[i].x - mean;
            sum += diff * diff;
        }
    }
    variance = sum / me->num_selected;
    stddev = sqrt(variance);

    /* Afficher les statistiques */
    printf("X Statistics: Mean=%.2f, StdDev=%.2f (%d points)\n",
           mean, stddev, me->num_selected);

    /* Créer le prompt avec les statistiques */
    sprintf(prompt, "Current X: Mean=%.1f, StdDev=%.1f\nNew X coordinate:",
            mean, stddev);

    char default_val[128];
    sprintf(default_val, "%.0lf", mean);

    value_str = GetString(prompt, default_val);

    //value_str = GetString(prompt, "109");
    if (!value_str) {
        printf("Modification cancelled\n");
        return;
    }

    new_x = atoi(value_str);

    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            me->points[i].x = new_x;
        }
    }

    printf("%d points aligned on X=%d\n", me->num_selected, new_x);

    free(value_str);

    /* Redessiner */
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void align_modify_y(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *value_str;
    char prompt[256];
    int new_y, i;
    double sum = 0.0, mean = 0.0, variance = 0.0, stddev = 0.0;

    if (me->num_selected == 0) {
        printf("No point selected\n");
        return;
    }

    /* Sauvegarder l'état pour undo */
    save_state(me);

    /* Calculer la moyenne */
    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            sum += me->points[i].y;
        }
    }
    mean = sum / me->num_selected;

    /* Calculer l'écart-type */
    sum = 0.0;
    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            double diff = me->points[i].y - mean;
            sum += diff * diff;
        }
    }
    variance = sum / me->num_selected;
    stddev = sqrt(variance);

    /* Afficher les statistiques */
    printf("Y Statistics: Mean=%.2f, StdDev=%.2f (%d points)\n",
           mean, stddev, me->num_selected);

    /* Créer le prompt avec les statistiques */
    sprintf(prompt, "Current Y: Mean=%.1f, StdDev=%.1f\nNew Y coordinate:",
            mean, stddev);

    char default_val[128];
    sprintf(default_val, "%.0lf", mean);

    value_str = GetString(prompt, default_val);
    //value_str = GetString(prompt, "100");
    if (!value_str) {
        printf("Modification cancelled\n");
        return;
    }

    new_y = atoi(value_str);

    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            me->points[i].y = new_y;
        }
    }

    printf("%d points aligned on Y=%d\n", me->num_selected, new_y);

    free(value_str);

    /* Redessiner */
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void align_modify_z(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *value_str;
    char prompt[256];
    int new_z, i;
    double sum = 0.0, mean = 0.0, variance = 0.0, stddev = 0.0;

    if (me->num_selected == 0) {
        printf("No point selected\n");
        return;
    }

    /* Sauvegarder l'état pour undo */
    save_state(me);

    /* Calculer la moyenne */
    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            sum += me->points[i].z;
        }
    }
    mean = sum / me->num_selected;

    /* Calculer l'écart-type */
    sum = 0.0;
    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            double diff = me->points[i].z - mean;
            sum += diff * diff;
        }
    }
    variance = sum / me->num_selected;
    stddev = sqrt(variance);

    /* Afficher les statistiques */
    printf("Z Statistics: Mean=%.2f, StdDev=%.2f (%d points)\n",
           mean, stddev, me->num_selected);

    /* Créer le prompt avec les statistiques */
    sprintf(prompt, "Current Z: Mean=%.1f, StdDev=%.1f\nNew Z coordinate:",
            mean, stddev);

    char default_val[128];
    sprintf(default_val, "%.0lf", mean);

    value_str = GetString(prompt, default_val);
    //value_str = GetString(prompt, "100");
    if (!value_str) {
        printf("Modification cancelled\n");
        return;
    }

    new_z = atoi(value_str);

    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            me->points[i].z = new_z;
        }
    }

    printf("%d points aligned on Z=%d\n", me->num_selected, new_z);

    free(value_str);

    /* Redessiner */
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void align_modify_type(Widget w, void *data)
{
    MyProgram *me = (MyProgram *)data;
    char *value_str;
    int new_type, i, j;
    int num_points_changed = 0;
    int num_panels_changed = 0;
    int num_edges_changed = 0;
    int num_cables_changed = 0;

    if (me->num_selected == 0) {
        printf("No point selected\n");
        return;
    }

    /* Sauvegarder l'état pour undo */
    save_state(me);

    value_str = GetString("New type (selected points/panels/edges/cables):", "1");
    if (!value_str) {
        printf("Modification cancelled\n");
        return;
    }

    new_type = atoi(value_str);

    /* Modifier le type des points selected */
    for (i = 0; i < me->num_points; i++) {
        if (me->points[i].used && me->points[i].selected) {
            me->points[i].type = new_type;
            num_points_changed++;
        }
    }

    /* Modifier le type des paneles si tous leurs points sont sélectionnés */
    for (i = 0; i < me->num_panels; i++) {
        int all_selected = 1;
        if (me->panels[i].num_points == 0) continue;

        /* Vérifier si tous les points du panele sont sélectionnés */
        for (j = 0; j < me->panels[i].num_points; j++) {
            int p_idx = me->panels[i].points[j];
            if (!me->points[p_idx].selected) {
                all_selected = 0;
                break;
            }
        }

        if (all_selected) {
            me->panels[i].type = new_type;
            num_panels_changed++;
        }
    }

    /* Modifier le type des côtés des paneles si les deux extrémités sont sélectionnées */
    for (i = 0; i < me->num_panels; i++) {
        for (j = 0; j < me->panels[i].num_points; j++) {
            int p1 = me->panels[i].points[j];
            int p2 = me->panels[i].points[(j+1) % me->panels[i].num_points];

            /* Si c'est le dernier côté d'un panele non fermé, on ne le traite pas */
            if (j == me->panels[i].num_points - 1 && !me->panels[i].closed) {
                continue;
            }

            /* Si les deux extrémités du côté sont sélectionnées */
            if (me->points[p1].selected && me->points[p2].selected) {
                me->panels[i].edge_types[j] = new_type;
                num_edges_changed++;
            }
        }
    }

    /* Modifier le type des cables si les deux extrémités sont sélectionnées */
    for (i = 0; i < me->num_cables; i++) {
        int p1 = me->cables[i].p1;
        int p2 = me->cables[i].p2;

        if (me->points[p1].selected && me->points[p2].selected) {
            me->cables[i].type = new_type;
            num_cables_changed++;
        }
    }

    printf("Type %d applied: %d points, %d panels, %d edges, %d cables\n",
           new_type, num_points_changed, num_panels_changed,
           num_edges_changed, num_cables_changed);

    free(value_str);

    /* Redessiner */
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

/* ===== FONCTIONS POUR UNDO (Ctrl+Z) ===== */

void save_state(MyProgram *me)
{
    int i;

    /* Si le stack est plein, décaler tous les états vers le bas */
    if (me->undo_count >= MAX_UNDO) {
        for (i = 0; i < MAX_UNDO - 1; i++) {
            me->undo_stack[i] = me->undo_stack[i + 1];
        }
        me->undo_count = MAX_UNDO - 1;
    }

    /* Sauvegarder l'état actuel au sommet du stack */
    UndoState *state = &me->undo_stack[me->undo_count];

    /* Copier tous les points */
    for (i = 0; i < MAX_POINTS; i++) {
        state->points[i] = me->points[i];
    }
    state->num_points = me->num_points;

    /* Copier tous les paneles */
    for (i = 0; i < MAX_PANELS; i++) {
        state->panels[i] = me->panels[i];
    }
    state->num_panels = me->num_panels;

    /* Copier tous les cables */
    for (i = 0; i < MAX_CABLES; i++) {
        state->cables[i] = me->cables[i];
    }
    state->num_cables = me->num_cables;

    /* Copier tous les liens */
    for (i = 0; i < MAX_LINKS; i++) {
        state->links[i] = me->links[i];
    }
    state->num_links = me->num_links;

    me->undo_count++;
}

void undo_action(MyProgram *me)
{
    int i;

    if (me->undo_count == 0) {
        printf("No action to undo\n");
        return;
    }

    /* Récupérer le dernier état sauvegardé */
    me->undo_count--;
    UndoState *state = &me->undo_stack[me->undo_count];

    /* Restaurer tous les points */
    for (i = 0; i < MAX_POINTS; i++) {
        me->points[i] = state->points[i];
    }
    me->num_points = state->num_points;

    /* Restaurer tous les paneles */
    for (i = 0; i < MAX_PANELS; i++) {
        me->panels[i] = state->panels[i];
    }
    me->num_panels = state->num_panels;

    /* Restaurer tous les cables */
    for (i = 0; i < MAX_CABLES; i++) {
        me->cables[i] = state->cables[i];
    }
    me->num_cables = state->num_cables;

    /* Restaurer tous les liens */
    for (i = 0; i < MAX_LINKS; i++) {
        me->links[i] = state->links[i];
    }
    me->num_links = state->num_links;

    printf("Action undone (Ctrl+Z)\n");

    /* Redessiner */
        /* Redraw handled by gtk_widget_queue_draw in gtk3_main.c */
}

void key_pressed(Widget w, char *input, int up_or_down, void *data)
{
    MyProgram *me = (MyProgram *)data;

    /* up_or_down: 0 = key down, 1 = key up */
    if (up_or_down != 0) return;  /* Ne traiter que les appuis */

    /* Détecter Ctrl+Z */
    if (input && (input[0] == 26 || input[0] == 'z'-'a'+1)) {  /* ASCII 26 = Ctrl+Z */
        undo_action(me);
    }
}
