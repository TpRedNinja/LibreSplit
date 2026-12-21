/** \file wr.c
 *
 * Implementation of the "World Record" component
 */
#include "components.h"

/**
 * @brief The component representing the saved World Record
 */
typedef struct LSWr {
    LSComponent base; /*!< The base struct that is extended */
    GtkWidget* container; /*!< The container for the world record */
    GtkWidget* world_record_label; /*!< The label showing the "World record" text */
    GtkWidget* world_record; /*!< The label showing the world record time */
} LSWr;
extern LSComponentOps ls_wr_operations;

#define WORLD_RECORD "World Record"

typedef enum LSWRAlignment {
    LS_WR_ALIGN_LEFT,
    LS_WR_ALIGN_CENTER,
    LS_WR_ALIGN_RIGHT
} LSWRAlignment;

static const LSComponentOption wr_alignment_options[] = {
    { .key = LS_WR_ALIGN_LEFT, .label = "Left" },
    { .key = LS_WR_ALIGN_CENTER, .label = "Center" },
    { .key = LS_WR_ALIGN_RIGHT, .label = "Right" },
    { 0 }
};

static const LSComponentSetting wr_settings[] = {
    { .key = "show_holder", .label = "Show world record name", .val = { .type = LS_COMPONENT_SETTING_BOOLEAN, .bool_val = false } },
    { .key = "text_allignment", .label = "Text Alignment", .options = wr_alignment_options, .val = { .type = LS_COMPONENT_SETTING_OPTIONS, .int_val = LS_WR_ALIGN_CENTER } },
    { NULL }
};

/**
 * Constructor
 */
LSComponent* ls_component_wr_new(json_t* settings)
{
    LSWr* self;

    self = malloc(sizeof(LSWr));
    if (!self) {
        return NULL;
    }

    self->base.ops = &ls_wr_operations;
    ls_component_settings_load((LSComponent*)self, settings);

    self->container = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    add_class(self->container, "statistics");
    add_class(self->container, "world-record-container");

    self->world_record_label = gtk_label_new(WORLD_RECORD);
    add_class(self->world_record_label, "world-record-label");
    gtk_box_append(GTK_BOX(self->container), self->world_record_label);
    gtk_widget_set_visible(self->world_record_label, FALSE);

    self->world_record = gtk_label_new(NULL);
    add_class(self->world_record, "world-record");
    add_class(self->world_record, "time");
    gtk_widget_set_halign(self->world_record, GTK_ALIGN_END);
    gtk_box_append(GTK_BOX(self->container), self->world_record);
    gtk_widget_set_visible(self->world_record, FALSE);

    return (LSComponent*)self;
}

/**
 * Destructor
 *
 * @param self The component to destroy
 */
static void wr_delete(LSComponent* self)
{
    free(self);
}

/**
 * Returns the World Record GTK widget.
 *
 * @param self The World Record component itself.
 * @return The container as a GTK Widget.
 */
static GtkWidget* wr_widget(LSComponent* self)
{
    return ((LSWr*)self)->container;
}

/**
 * Function to execute when ls_app_window_show_game is executed.
 *
 * @param self_ The World Record component itself.
 * @param game The game struct instance.
 * @param timer The timer instance.
 */
static void wr_show_game(LSComponent* self_,
    const ls_game* game, const ls_timer* timer)
{
    LSWr* self = (LSWr*)self_;
    bool showholder = ls_component_settings_get(self_, "show_holder")->bool_val;
    int allignment = ls_component_settings_get(self_, "text_allignment")->int_val;
    if (ls_time_get_by_method(game->world_record, game->comparison_method)) {
        char str[256];
        char str_512[512];
        ls_time_string(str, ls_time_get_by_method(game->world_record, game->comparison_method));
        if (showholder)
        {
            if(game->world_record_holder != NULL && game->world_record_holder[0] != '\0')
            {
                snprintf(str_512, sizeof(str_512), "World record is %s by %s", str, game->world_record_holder);
            } else
            {
                snprintf(str_512, sizeof(str_512), "World record is %s",str);
            }
            gtk_widget_set_hexpand(self->world_record, TRUE);
            // set allignment 
            if (allignment == LS_WR_ALIGN_LEFT)
                gtk_widget_set_halign(self->world_record, GTK_ALIGN_START);
            else if(allignment == LS_WR_ALIGN_CENTER)
                gtk_widget_set_halign(self->world_record, GTK_ALIGN_CENTER);
            else
                gtk_widget_set_halign(self->world_record, GTK_ALIGN_END);
            //display text
            gtk_label_set_text(GTK_LABEL(self->world_record), str_512);
            gtk_widget_set_visible(self->world_record, TRUE);
        } else
        {
            gtk_widget_set_halign(self->world_record_label, GTK_ALIGN_START);
            gtk_widget_set_hexpand(self->world_record_label, TRUE);
            gtk_label_set_text(GTK_LABEL(self->world_record), str);
            gtk_widget_set_visible(self->world_record, TRUE);
            gtk_widget_set_visible(self->world_record_label, TRUE);
        }
    }
}

static void wr_unsplit(LSComponent* self, const ls_timer* timer)
{
    wr_show_game(self, timer->game, timer);
}

/**
 * Function to execute when ls_app_window_clear_game is executed.
 *
 * @param self_ The best time component itself.
 */
static void wr_clear_game(LSComponent* self_)
{
    LSWr* self = (LSWr*)self_;
    gtk_widget_set_visible(self->world_record_label, FALSE);
    gtk_widget_set_visible(self->world_record, FALSE);
}

/**
 * Function to execute when ls_app_window_draw is executed.
 *
 * @param self_ The World Record component itself.
 * @param game The game struct instance.
 * @param timer The timer instance.
 */
static void wr_draw(LSComponent* self_, const ls_game* game,
    const ls_timer* timer)
{
    LSWr* self = (LSWr*)self_;
    char str[256];
    long long wr_time = ls_time_get_by_method(game->world_record, game->comparison_method);
    long long current_time = ls_time_get_by_method(timer->split_times[game->split_count - 1], game->comparison_method);
    if (timer->curr_split == game->split_count && wr_time) {
        if (current_time && current_time < wr_time) {
            ls_time_string(str, current_time);
        } else {
            ls_time_string(str, wr_time);
        }

        gtk_label_set_text(GTK_LABEL(self->world_record), str);
    }
}

LSComponentOps ls_wr_operations = {
    .delete = wr_delete,
    .widget = wr_widget,
    .show_game = wr_show_game,
    .clear_game = wr_clear_game,
    .draw = wr_draw,
    .unsplit = wr_unsplit,
    .settings = wr_settings
};
