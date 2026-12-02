#include <gtk/gtk.h>

// 버튼 클릭 이벤트 처리
static void button_clicked(GtkButton *button, gpointer data)
{
    (void)button;

    gtk_label_set_text(GTK_LABEL(data), "Button clicked!");
}

// GUI 윈도우 및 위젯 생성
static void activate(GtkApplication *app, gpointer data)
{
    (void)data;

    GtkWidget *window;
    GtkWidget *box;
    GtkWidget *label;
    GtkWidget *button;

    // 윈도우 생성
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK4 Basic");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 200);

    // 위젯 배치 영역 생성
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_top(box, 40);
    gtk_widget_set_margin_start(box, 30);
    gtk_widget_set_margin_end(box, 30);

    // 레이블과 버튼 생성
    label = gtk_label_new("Hello, GTK4!");
    button = gtk_button_new_with_label("Click Me");

    // 위젯 배치
    gtk_box_append(GTK_BOX(box), label);
    gtk_box_append(GTK_BOX(box), button);
    gtk_window_set_child(GTK_WINDOW(window), box);

    // 버튼과 콜백 함수 연결
    g_signal_connect(button, "clicked",
                     G_CALLBACK(button_clicked), label);

    // 윈도우 표시
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[])
{
    GtkApplication *app;
    int status;

    // GTK 애플리케이션 생성 및 실행
    app = gtk_application_new("org.lab3.gtkbasic",
                              G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(app, "activate",
                     G_CALLBACK(activate), NULL);

    status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return status;
}