#include <gtk/gtk.h>
#include "ghelper_core.h"

// UI elements (using proper types)
static GtkWidget *fan_combo;
static GtkAdjustment *bat_adj;
static GtkAdjustment *kbd_adj;

// Callback for Apply button
static void on_apply_clicked(GtkWidget *widget, gpointer data) {
    int fan_mode = gtk_combo_box_get_active(GTK_COMBO_BOX(fan_combo));
    int bat_limit = (int)gtk_adjustment_get_value(bat_adj);
    int kbd_bright = (int)gtk_adjustment_get_value(kbd_adj);

    int errors = 0;
    if (gh_set_fan_mode(fan_mode) != 0) errors++;
    if (gh_set_battery_limit(bat_limit) != 0) errors++;
    if (gh_set_kbd_brightness(kbd_bright) != 0) errors++;

    if (errors > 0) {
        GtkWidget *dialog = gtk_message_dialog_new(NULL, GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK,
                                                  "Hata: Ayarlar uygulanamadı. Lütfen uygulamayı 'sudo' ile çalıştırdığınızdan emin olun.");
        g_signal_connect(dialog, "response", G_CALLBACK(gtk_window_destroy), NULL);
        gtk_widget_show(dialog);
    }
}

static void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "ASUS G-Helper (Linux Port)");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 350);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_widget_set_margin_start(vbox, 20);
    gtk_widget_set_margin_end(vbox, 20);
    gtk_widget_set_margin_top(vbox, 20);
    gtk_widget_set_margin_bottom(vbox, 20);
    gtk_window_set_child(GTK_WINDOW(window), vbox);

    // --- Fan Mode Section ---
    GtkWidget *lbl_fan = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(lbl_fan), "<b>Fan Modu (Performans Politikası)</b>");
    gtk_box_append(GTK_BOX(vbox), lbl_fan);

    fan_combo = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(fan_combo), "Balanced (Dengeli)");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(fan_combo), "Turbo (Performans)");
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(fan_combo), "Silent (Sessiz)");
    
    int current_fan;
    gh_get_fan_mode(&current_fan);
    gtk_combo_box_set_active(GTK_COMBO_BOX(fan_combo), (current_fan >= 0 && current_fan <= 2) ? current_fan : 0);
    gtk_box_append(GTK_BOX(vbox), fan_combo);

    // --- Battery Limit Section ---
    GtkWidget *lbl_bat = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(lbl_bat), "<b>Batarya Şarj Limiti (%)</b>");
    gtk_box_append(GTK_BOX(vbox), lbl_bat);

    int current_bat;
    if (gh_get_battery_limit(&current_bat) != 0) current_bat = 100;
    bat_adj = gtk_adjustment_new((double)current_bat, 60.0, 100.0, 20.0, 20.0, 0.0);
    GtkWidget *bat_scale = gtk_scale_new(GTK_ORIENTATION_HORIZONTAL, bat_adj);
    gtk_scale_set_digits(GTK_SCALE(bat_scale), 0);
    gtk_scale_set_has_origin(GTK_SCALE(bat_scale), TRUE);
    gtk_scale_add_mark(GTK_SCALE(bat_scale), 60.0, GTK_POS_BOTTOM, "60");
    gtk_scale_add_mark(GTK_SCALE(bat_scale), 80.0, GTK_POS_BOTTOM, "80");
    gtk_scale_add_mark(GTK_SCALE(bat_scale), 100.0, GTK_POS_BOTTOM, "100");
    gtk_box_append(GTK_BOX(vbox), bat_scale);

    // --- Keyboard Brightness Section ---
    GtkWidget *lbl_kbd = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(lbl_kbd), "<b>Klavye Parlaklığı (0-3)</b>");
    gtk_box_append(GTK_BOX(vbox), lbl_kbd);

    int current_kbd;
    if (gh_get_kbd_brightness(&current_kbd) != 0) current_kbd = 0;
    kbd_adj = gtk_adjustment_new((double)current_kbd, 0.0, 3.0, 1.0, 1.0, 0.0);
    GtkWidget *kbd_scale = gtk_scale_new(GTK_ORIENTATION_HORIZONTAL, kbd_adj);
    gtk_scale_set_digits(GTK_SCALE(kbd_scale), 0);
    gtk_box_append(GTK_BOX(vbox), kbd_scale);

    // --- Separator ---
    gtk_box_append(GTK_BOX(vbox), gtk_separator_new(GTK_ORIENTATION_HORIZONTAL));

    // --- Apply Button ---
    GtkWidget *btn_apply = gtk_button_new_with_label("Ayarları Uygula");
    gtk_widget_add_css_class(btn_apply, "suggested-action");
    g_signal_connect(btn_apply, "clicked", G_CALLBACK(on_apply_clicked), NULL);
    gtk_box_append(GTK_BOX(vbox), btn_apply);

    gtk_widget_show(window);
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new("com.emir.ghelper", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}
