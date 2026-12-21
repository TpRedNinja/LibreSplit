/** \file comparison.c
 *
 * Implementation of the "Current Comparison" component
 */
#include "components.h"

typedef struct LSComparison {
    LSComponent base; /*!< The base struct that is extended */
    GtkWidget* container; /*!< The container for the comparison */
    GtkWidget* comparison_label; /*!< The label showing the "Current Comparison" text */
    GtkWidget* comparison; /*!< The label showing the active comparisons name */
} LSComparison;

extern LSComponentOps ls_comparison_operations;

#define CURRENT_COMPARISON "Current Comparison"

LSComponent* ls_component_comparison_new(json_t* settings)
{
    LSComparison* self;

    self = malloc(sizeof(LSComparison));
    if (!self) {
        return NULL;
    }

    self->base.ops = &ls_comparison_operations;
    ls_component_settings_load((LSComponent*)self, settings);

    self->container = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    add_class(self->container, "statistics");
    add_class(self->container, "comparison-container");

    self->comparison_label = gtk_label_new(CURRENT_COMPARISON);
    add_class(self->comparison_label, "comparison-label");
    gtk_box_append(GTK_BOX(self->container), self->comparison_label);

    self->comparison = gtk_label_new(NULL);
    add_class(self->comparison, "comparison");
    add_class(self->comparison, "name");
    gtk_widget_set_halign(self->comparison, GTK_ALIGN_END);
    gtk_box_append(GTK_BOX(self->container), self->comparison);

    return (LSComponent*)self;
}

/**
 * Destructor
 *
 * @param self The component to destroy
 */
static void comparison_delete(LSComponent* self)
{
    free(self);
}

/**
 * Returns the Current Comparison GTK widget.
 *
 * @param self The Current Comparison component itself.
 * @return The container as a GTK Widget.
 */
static GtkWidget* comparison_widget(LSComponent* self)
{
    return ((LSComparison*)self)->container;
}

/**
 * Function to execute when ls_app_window_show_game is executed.
 *
 * @param self_ The Current Comparison component itself.
 * @param game The game struct instance.
 * @param timer The timer instance.
 */
static void comparison_show_game(LSComponent* self_, const ls_game* game, 
    const ls_timer* timer)
{
    LSComparison* self = (LSComparison*)self_;
    gtk_widget_set_halign(self->comparison_label, GTK_ALIGN_START);
    gtk_widget_set_hexpand(self->comparison_label, TRUE);
    gtk_label_set_text(GTK_LABEL(self->comparison), ls_comparison_name(game, game->active_comparison));   
}

/**
 * Function to execute when ls_app_window_draw is executed.
 *
 * @param self_ The Current Comparison component itself.
 * @param game The game struct instance.
 * @param timer The timer instance.
 */
static void comparison_draw(LSComponent* self_, const ls_game* game, 
    const ls_timer* timer)
{
    LSComparison* self = (LSComparison*)self_;
    const char* name;
    name = ls_comparison_name(game, game->active_comparison);
    if (strcmp(gtk_label_get_text(GTK_LABEL(self->comparison)), name) != 0)
        gtk_label_set_text(GTK_LABEL(self->comparison), name);
}

LSComponentOps ls_comparison_operations = {
    .delete = comparison_delete,
    .widget = comparison_widget,
    .show_game = comparison_show_game,
    .draw = comparison_draw
};