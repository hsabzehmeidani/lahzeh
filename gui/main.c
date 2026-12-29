/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <gtk/gtk.h>
#include <fontconfig/fontconfig.h>
#include "lahzeh.h"

char path[LEN_PATH];

static const char *const months[] = {
    "فروردین", "اردیبهشت", "خرداد", "تیر", "مرداد", "شهریور",
    "مهر", "آبان", "آذر", "دی", "بهمن", "اسفند", NULL
};
static const char *const lunar_months[] = {
    "محرم", "صفر", "ربیع‌الاول", "ربیع‌الثانی", "جمادی‌الاول", "جمادی‌الثانی",
    "رجب", "شعبان", "رمضان", "شوال", "ذی‌القعده", "ذی‌الحجه"
};
static const char *const weekdays[] = {
    "یکشنبه", "دوشنبه", "سه‌شنبه", "چهارشنبه", "پنجشنبه", "جمعه", "شنبه"
};

struct calendar_view
{
    GtkWindow *window;
    struct locale locale;
    struct lahzeh_date today, selected;
    GtkWidget *previous, *next, *heading, *days[42];
    GtkWidget *weekday, *day, *solar, *lunar, *gregorian, *events;
    GtkWidget *picker, *year, *month;
};

static GtkWidget *
label (GtkWidget *parent, const char *text, const char *style)
{
    GtkWidget *widget = gtk_label_new (text);
    gtk_widget_add_css_class (widget, style);
    gtk_box_append (GTK_BOX (parent), widget);
    return widget;
}

static void
append_event (const char *text, void *data)
{
    GString *events = data;
    if (events->len)
        g_string_append (events, "\n\n");
    g_string_append (events, text);
}

static void
show_details (struct calendar_view *view, const struct lahzeh_date dates[3],
              const char *events)
{
    struct lahzeh_date solar = dates[LAHZEH_SOLAR];
    struct lahzeh_date lunar = dates[LAHZEH_LUNAR];
    struct lahzeh_date civil = dates[LAHZEH_GREGORIAN];
    char number[LEN_DIGITS], year[LEN_DIGITS], text[LEN_PRINT];

    gtk_label_set_text (GTK_LABEL (view->weekday), weekdays[solar.week]);
    format_number (number, 1, solar.day, true);
    gtk_label_set_text (GTK_LABEL (view->day), number);
    format_number (year, 1, solar.year, true);
    g_snprintf (text, sizeof text, "%s %s", months[solar.month - 1], year);
    gtk_label_set_text (GTK_LABEL (view->solar), text);
    gtk_menu_button_set_label (GTK_MENU_BUTTON (view->heading), text);
    char *title = g_strdup_printf ("لحظه — %s %s", number, text);
    gtk_window_set_title (view->window, title);
    g_free (title);

    g_snprintf (text, sizeof text, "%04d · %02d · %02d", civil.year, civil.month, civil.day);
    gtk_label_set_text (GTK_LABEL (view->gregorian), text);
    if (lunar.day > 0)
    {
        format_number (number, 1, lunar.day, true);
        format_number (year, 1, lunar.year, true);
        g_snprintf (text, sizeof text, "%s %s %s", number, lunar_months[lunar.month - 1], year);
    }
    else
        g_strlcpy (text, "پیش از مبدأ قمری", sizeof text);
    gtk_label_set_text (GTK_LABEL (view->lunar), text);
    gtk_label_set_text (GTK_LABEL (view->events), *events ? events : "مناسبتی ثبت نشده است");
    GtkWidget *scroll = gtk_widget_get_ancestor (view->events, GTK_TYPE_SCROLLED_WINDOW);
    gtk_adjustment_set_value (gtk_scrolled_window_get_vadjustment (GTK_SCROLLED_WINDOW (scroll)), 0);
}

static void
render (struct calendar_view *view)
{
    struct lahzeh_date selected = view->selected;
    int length = lahzeh_month_length (LAHZEH_SOLAR, LAHZEH_IRAN, selected.year, selected.month);
    view->selected.day = MIN (selected.day, length);
    gtk_widget_set_sensitive (view->previous, selected.year > 1 || selected.month > 1);
    gtk_widget_set_sensitive (view->next, selected.year < SH_YEAR_MAX || selected.month < 12);

    struct lahzeh_date input = { selected.year, selected.month, 1, 0 };
    struct lahzeh_date dates[3];
    lahzeh_convert (LAHZEH_SOLAR, LAHZEH_IRAN, input, dates);
    int offset = (dates[LAHZEH_SOLAR].week + 1) % 7;
    GString *events = g_string_new (NULL);
    for (int i = 0; i < 42; i++)
    {
        GtkWidget *button = view->days[i];
        input.day = i - offset + 1;
        bool valid = input.day >= 1 && input.day <= length;
        gtk_widget_set_visible (button, i / 7 <= (offset + length - 1) / 7);
        gtk_widget_set_sensitive (button, valid);
        gtk_widget_set_opacity (button, valid ? 1 : 0);
        if (!valid)
            continue;

        lahzeh_convert (LAHZEH_SOLAR, LAHZEH_IRAN, input, dates);
        g_string_truncate (events, 0);
        for (int c = 0; c < LAHZEH_CALENDAR_COUNT; c++)
            visit_events (view->locale, dates[c], c, append_event, events);

        const char *classes[] = { "day", NULL, NULL, NULL, NULL, NULL };
        int count = 1;
        if (dates[0].week == 5 || strstr (events->str, "تعطیل"))
            classes[count++] = "holiday";
        if (events->len)
            classes[count++] = "marked";
        if (view->today.year == input.year && view->today.month == input.month
                && view->today.day == input.day)
            classes[count++] = "today";
        if (input.day == view->selected.day)
        {
            classes[count++] = "selected";
            show_details (view, dates, events->str);
        }
        gtk_widget_set_css_classes (button, classes);
        char number[LEN_DIGITS];
        format_number (number, 1, input.day, true);
        gtk_button_set_label (GTK_BUTTON (button), number);
        gtk_widget_set_tooltip_text (button, events->len && input.day != view->selected.day
                                      ? events->str : NULL);
        g_object_set_data (G_OBJECT (button), "day", GINT_TO_POINTER (input.day));
    }
    g_string_free (events, TRUE);
}

static void
select_day (GtkWidget *button, struct calendar_view *view)
{
    view->selected.day = GPOINTER_TO_INT (g_object_get_data (G_OBJECT (button), "day"));
    render (view);
}

static void
change_month (GtkWidget *button, struct calendar_view *view)
{
    int index = (view->selected.year - 1) * 12 + view->selected.month - 1;
    index += button == view->next ? 1 : -1;
    if (index < 0 || index >= SH_YEAR_MAX * 12)
        return;
    view->selected.year = index / 12 + 1;
    view->selected.month = index % 12 + 1;
    render (view);
}

static bool
read_today (struct calendar_view *view)
{
    GTimeZone *zone = g_time_zone_new_identifier ("Asia/Tehran");
    if (!zone)
        return false;
    GDateTime *now = g_date_time_new_now (zone);
    g_time_zone_unref (zone);
    struct lahzeh_date input, dates[3];
    g_date_time_get_ymd (now, &input.year, &input.month, &input.day);
    input.week = 0;
    g_date_time_unref (now);
    if (!lahzeh_convert (LAHZEH_GREGORIAN, LAHZEH_IRAN, input, dates)
            || dates[LAHZEH_SOLAR].day < 1)
        return false;
    view->today = dates[LAHZEH_SOLAR];
    return true;
}

static void
go_today (GtkWidget *button, struct calendar_view *view)
{
    (void) button;
    read_today (view);
    view->selected = view->today;
    render (view);
}

static void
open_picker (GtkWidget *popover, struct calendar_view *view)
{
    (void) popover;
    gtk_spin_button_set_value (GTK_SPIN_BUTTON (view->year), view->selected.year);
    gtk_drop_down_set_selected (GTK_DROP_DOWN (view->month), view->selected.month - 1);
}

static void
jump (GtkWidget *button, struct calendar_view *view)
{
    (void) button;
    gtk_spin_button_update (GTK_SPIN_BUTTON (view->year));
    view->selected.year = gtk_spin_button_get_value_as_int (GTK_SPIN_BUTTON (view->year));
    view->selected.month = gtk_drop_down_get_selected (GTK_DROP_DOWN (view->month)) + 1;
    gtk_popover_popdown (GTK_POPOVER (view->picker));
    render (view);
}

static GtkWidget *
navigation (struct calendar_view *view)
{
    GtkWidget *bar = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 8);
    view->previous = gtk_button_new_from_icon_name ("go-previous-symbolic");
    view->next = gtk_button_new_from_icon_name ("go-next-symbolic");
    gtk_widget_add_css_class (view->previous, "nav");
    gtk_widget_add_css_class (view->next, "nav");
    gtk_widget_set_tooltip_text (view->previous, "ماه قبل");
    gtk_widget_set_tooltip_text (view->next, "ماه بعد");
    view->heading = gtk_menu_button_new ();
    gtk_widget_add_css_class (view->heading, "heading");
    gtk_widget_set_hexpand (view->heading, TRUE);
    gtk_widget_set_halign (view->heading, GTK_ALIGN_CENTER);
    gtk_box_append (GTK_BOX (bar), view->previous);
    gtk_box_append (GTK_BOX (bar), view->heading);
    gtk_box_append (GTK_BOX (bar), view->next);
    g_signal_connect (view->previous, "clicked", G_CALLBACK (change_month), view);
    g_signal_connect (view->next, "clicked", G_CALLBACK (change_month), view);

    view->picker = gtk_popover_new ();
    GtkWidget *fields = gtk_box_new (GTK_ORIENTATION_VERTICAL, 8);
    view->month = gtk_drop_down_new_from_strings (months);
    view->year = gtk_spin_button_new_with_range (1, SH_YEAR_MAX, 1);
    gtk_widget_set_direction (view->year, GTK_TEXT_DIR_LTR);
    GtkWidget *apply = gtk_button_new_with_label ("نمایش");
    gtk_widget_add_css_class (apply, "suggested-action");
    gtk_box_append (GTK_BOX (fields), view->month);
    gtk_box_append (GTK_BOX (fields), view->year);
    gtk_box_append (GTK_BOX (fields), apply);
    gtk_popover_set_child (GTK_POPOVER (view->picker), fields);
    gtk_menu_button_set_popover (GTK_MENU_BUTTON (view->heading), view->picker);
    g_signal_connect (view->picker, "show", G_CALLBACK (open_picker), view);
    g_signal_connect (apply, "clicked", G_CALLBACK (jump), view);
    return bar;
}

static GtkWidget *
month_grid (struct calendar_view *view)
{
    GtkWidget *grid = gtk_grid_new ();
    gtk_grid_set_column_homogeneous (GTK_GRID (grid), TRUE);
    gtk_grid_set_row_spacing (GTK_GRID (grid), 3);
    gtk_grid_set_column_spacing (GTK_GRID (grid), 4);
    gtk_widget_set_vexpand (grid, TRUE);
    for (int i = 0; i < 7; i++)
    {
        GtkWidget *name = gtk_label_new (weekdays[(i + 6) % 7]);
        gtk_widget_add_css_class (name, i == 6 ? "friday" : "weekday");
        gtk_grid_attach (GTK_GRID (grid), name, i, 0, 1, 1);
    }
    for (int i = 0; i < 42; i++)
    {
        GtkWidget *button = gtk_button_new ();
        view->days[i] = button;
        gtk_widget_set_hexpand (button, TRUE);
        gtk_widget_set_vexpand (button, TRUE);
        gtk_widget_add_css_class (button, "day");
        gtk_grid_attach (GTK_GRID (grid), button, i % 7, i / 7 + 1, 1, 1);
        g_signal_connect (button, "clicked", G_CALLBACK (select_day), view);
    }
    return grid;
}

static GtkWidget *
date_row (GtkWidget *panel, const char *calendar)
{
    GtkWidget *row = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 8);
    gtk_box_append (GTK_BOX (panel), row);
    label (row, calendar, "caption");
    GtkWidget *value = label (row, "", "equivalent");
    gtk_widget_set_hexpand (value, TRUE);
    gtk_widget_set_halign (value, GTK_ALIGN_END);
    return value;
}

static GtkWidget *
details (struct calendar_view *view)
{
    GtkWidget *panel = gtk_box_new (GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_size_request (panel, 228, -1);
    gtk_widget_set_hexpand (panel, FALSE);
    GtkWidget *date = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_add_css_class (date, "date");
    gtk_box_append (GTK_BOX (panel), date);
    view->weekday = label (date, "", "name");
    view->day = label (date, "", "number");
    view->solar = label (date, "", "solar");

    GtkWidget *info = gtk_box_new (GTK_ORIENTATION_VERTICAL, 6);
    gtk_widget_add_css_class (info, "details");
    gtk_widget_set_vexpand (info, TRUE);
    gtk_box_append (GTK_BOX (panel), info);
    view->gregorian = date_row (info, "میلادی");
    gtk_widget_set_direction (view->gregorian, GTK_TEXT_DIR_LTR);
    gtk_widget_set_halign (view->gregorian, GTK_ALIGN_START);
    view->lunar = date_row (info, "قمری");
    GtkWidget *title = label (info, "مناسبت‌ها", "events-title");
    gtk_label_set_xalign (GTK_LABEL (title), 0);
    GtkWidget *scroll = gtk_scrolled_window_new ();
    gtk_scrolled_window_set_policy (GTK_SCROLLED_WINDOW (scroll), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_widget_set_vexpand (scroll, TRUE);
    gtk_box_append (GTK_BOX (info), scroll);
    view->events = gtk_label_new ("");
    gtk_label_set_wrap (GTK_LABEL (view->events), TRUE);
    gtk_label_set_wrap_mode (GTK_LABEL (view->events), PANGO_WRAP_WORD_CHAR);
    gtk_label_set_max_width_chars (GTK_LABEL (view->events), 19);
    gtk_label_set_xalign (GTK_LABEL (view->events), 0);
    gtk_label_set_yalign (GTK_LABEL (view->events), 0);
    gtk_label_set_selectable (GTK_LABEL (view->events), TRUE);
    gtk_scrolled_window_set_child (GTK_SCROLLED_WINDOW (scroll), view->events);
    return panel;
}

static gboolean
key_pressed (GtkEventControllerKey *controller, guint key, guint code,
             GdkModifierType modifiers, struct calendar_view *view)
{
    (void) controller;
    (void) code;
    if (gtk_widget_get_visible (view->picker) || (modifiers & (GDK_CONTROL_MASK | GDK_ALT_MASK)))
        return FALSE;

    switch (key)
    {
        case GDK_KEY_Page_Up:
            change_month (view->previous, view);
            return TRUE;
        case GDK_KEY_Page_Down:
            change_month (view->next, view);
            return TRUE;
        case GDK_KEY_Home:
            go_today (NULL, view);
            return TRUE;
        default:
            return FALSE;
    }
}

static gboolean
refresh_today (gpointer data)
{
    struct calendar_view *view = data;
    struct lahzeh_date old = view->today;
    if (view->window && read_today (view) && (view->today.year != old.year || view->today.month != old.month
                            || view->today.day != old.day))
    {
        if (view->selected.year == old.year && view->selected.month == old.month
                && view->selected.day == old.day)
            view->selected = view->today;
        render (view);
    }
    return G_SOURCE_CONTINUE;
}

static void
activate (GtkApplication *app, struct calendar_view *view)
{
    GtkWindow *existing = gtk_application_get_active_window (app);
    if (existing)
    {
        gtk_window_present (existing);
        return;
    }

    gtk_widget_set_default_direction (GTK_TEXT_DIR_RTL);
    GtkCssProvider *css = gtk_css_provider_new ();
    char *file = g_build_filename (path, "res", "lahzeh.css", NULL);
    gtk_css_provider_load_from_path (css, file);
    g_free (file);
    gtk_style_context_add_provider_for_display (gdk_display_get_default (),
            GTK_STYLE_PROVIDER (css), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref (css);

    GtkWindow *window = GTK_WINDOW (gtk_application_window_new (app));
    view->window = window;
    g_object_add_weak_pointer (G_OBJECT (window), (gpointer *) &view->window);
    gtk_window_set_default_size (window, 744, 452);
    gtk_widget_add_css_class (GTK_WIDGET (window), "lahzeh");
    GtkWidget *header = gtk_header_bar_new ();
    gtk_window_set_titlebar (window, header);
    GtkWidget *title = gtk_label_new ("لحظه");
    gtk_widget_add_css_class (title, "title");
    gtk_header_bar_set_title_widget (GTK_HEADER_BAR (header), title);
    GtkWidget *today = gtk_button_new_with_label ("امروز");
    gtk_widget_add_css_class (today, "go-today");
    gtk_header_bar_pack_start (GTK_HEADER_BAR (header), today);
    g_signal_connect (today, "clicked", G_CALLBACK (go_today), view);

    GtkWidget *body = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 12);
    gtk_widget_add_css_class (body, "body");
    GtkWidget *calendar = gtk_box_new (GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_add_css_class (calendar, "calendar");
    gtk_box_append (GTK_BOX (calendar), navigation (view));
    gtk_box_append (GTK_BOX (calendar), month_grid (view));
    GtkWidget *key = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 24);
    gtk_widget_add_css_class (key, "key");
    label (key, "●  دارای مناسبت", "marker");
    label (key, "●  تعطیل", "friday");
    gtk_box_append (GTK_BOX (calendar), key);
    gtk_box_append (GTK_BOX (body), calendar);
    gtk_box_append (GTK_BOX (body), details (view));
    gtk_window_set_child (window, body);
    GtkEventController *keys = gtk_event_controller_key_new ();
    gtk_event_controller_set_propagation_phase (keys, GTK_PHASE_CAPTURE);
    g_signal_connect (keys, "key-pressed", G_CALLBACK (key_pressed), view);
    gtk_widget_add_controller (GTK_WIDGET (window), keys);
    view->selected = view->today;
    render (view);
    gtk_window_present (window);
}

int
main (int argc, char **argv)
{
    char *exe = g_file_read_link ("/proc/self/exe", NULL);
    if (!exe)
        return EXIT_FAILURE;
    char *bin = g_path_get_dirname (exe);
    char *root = g_path_get_dirname (bin);
    char *css = g_build_filename (root, "res", "lahzeh.css", NULL);
    if (!g_file_test (css, G_FILE_TEST_IS_REGULAR))
    {
        char *parent = g_path_get_dirname (root);
        g_free (root);
        root = parent;
    }
    g_free (css);
    g_strlcpy (path, root, sizeof path);
    g_free (exe);
    g_free (bin);
    g_free (root);

    struct event_catalog catalogs[3] = { 0 };
    struct calendar_view view = {
        .locale = { .catalogs = catalogs, .country = "IR", .lunar_mode = LAHZEH_IRAN }
    };
    if (!read_today (&view))
    {
        g_printerr ("Cannot determine today's date in Asia/Tehran. Check tzdata.\n");
        return EXIT_FAILURE;
    }
    /* Register the bundled font only for this process, before GTK starts. */
    char *font = g_build_filename (path, "res", "fonts", "Vazirmatn.ttf", NULL);
    if (!FcConfigAppFontAddFile (FcConfigGetCurrent (), (const FcChar8 *) font))
        g_warning ("Cannot load bundled font at %s", font);
    g_free (font);

    GtkApplication *app = gtk_application_new ("io.github.hsabzehmeidani.Lahzeh", 0);
    g_signal_connect (app, "activate", G_CALLBACK (activate), &view);
    guint timer = g_timeout_add_seconds (30, refresh_today, &view);
    int status = g_application_run (G_APPLICATION (app), argc, argv);
    g_source_remove (timer);
    g_object_unref (app);
    for (int i = 0; i < 3; i++)
        free (catalogs[i].data);
    return status;
}
