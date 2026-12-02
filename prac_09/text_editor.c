#include <gtk/gtk.h>

static GtkWidget *filename_entry;
static GtkWidget *status_label;
static GtkTextBuffer *buffer;

// 새 문서 생성
static void new_file(GtkButton *button, gpointer data)
{
    (void)button;
    (void)data;

    gtk_text_buffer_set_text(buffer, "", -1);
    gtk_editable_set_text(GTK_EDITABLE(filename_entry), "new.txt");
    gtk_label_set_text(GTK_LABEL(status_label), "New document");
}

// 파일 열기
static void open_file(GtkButton *button, gpointer data)
{
    (void)button;
    (void)data;

    const char *filename =
        gtk_editable_get_text(GTK_EDITABLE(filename_entry));

    gchar *contents = NULL;
    GError *error = NULL;

    if (g_file_get_contents(filename, &contents, NULL, &error))
    {
        gtk_text_buffer_set_text(buffer, contents, -1);
        gtk_label_set_text(GTK_LABEL(status_label), "File opened");
        g_free(contents);
    }
    else
    {
        gtk_label_set_text(GTK_LABEL(status_label), error->message);
        g_error_free(error);
    }
}

// 파일 저장
static void save_file(GtkButton *button, gpointer data)
{
    (void)button;
    (void)data;

    const char *filename =
        gtk_editable_get_text(GTK_EDITABLE(filename_entry));

    GtkTextIter start, end;
    GError *error = NULL;

    // 편집 영역의 전체 내용 가져오기
    gtk_text_buffer_get_bounds(buffer, &start, &end);
    gchar *text = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);

    // 파일에 내용 저장
    if (g_file_set_contents(filename, text, -1, &error))
    {
        gtk_label_set_text(GTK_LABEL(status_label), "File saved");
    }
    else
    {
        gtk_label_set_text(GTK_LABEL(status_label), error->message);
        g_error_free(error);
    }

    g_free(text);
}

// GUI 윈도우 및 위젯 생성
static void activate(GtkApplication *app, gpointer data)
{
    (void)data;

    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK4 Text Editor");
    gtk_window_set_default_size(GTK_WINDOW(window), 600, 400);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    GtkWidget *toolbar = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);

    gtk_widget_set_margin_top(box, 10);
    gtk_widget_set_margin_bottom(box, 10);
    gtk_widget_set_margin_start(box, 10);
    gtk_widget_set_margin_end(box, 10);

    // 파일명 입력창 생성
    filename_entry = gtk_entry_new();
    gtk_editable_set_text(GTK_EDITABLE(filename_entry), "sample.txt");
    gtk_widget_set_hexpand(filename_entry, TRUE);

    // 기능 버튼 생성
    GtkWidget *new_button = gtk_button_new_with_label("New");
    GtkWidget *open_button = gtk_button_new_with_label("Open");
    GtkWidget *save_button = gtk_button_new_with_label("Save");

    gtk_box_append(GTK_BOX(toolbar), filename_entry);
    gtk_box_append(GTK_BOX(toolbar), new_button);
    gtk_box_append(GTK_BOX(toolbar), open_button);
    gtk_box_append(GTK_BOX(toolbar), save_button);

    // 텍스트 편집 영역 생성
    GtkWidget *text_view = gtk_text_view_new();
    buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));

    GtkWidget *scroll = gtk_scrolled_window_new();
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), text_view);
    gtk_widget_set_vexpand(scroll, TRUE);

    // 상태 표시 레이블 생성
    status_label = gtk_label_new("Ready");

    gtk_box_append(GTK_BOX(box), toolbar);
    gtk_box_append(GTK_BOX(box), scroll);
    gtk_box_append(GTK_BOX(box), status_label);

    // 버튼 클릭 이벤트 연결
    g_signal_connect(new_button, "clicked", G_CALLBACK(new_file), NULL);
    g_signal_connect(open_button, "clicked", G_CALLBACK(open_file), NULL);
    g_signal_connect(save_button, "clicked", G_CALLBACK(save_file), NULL);

    gtk_window_set_child(GTK_WINDOW(window), box);
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[])
{
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.lab3.texteditor",
                              G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);

    return status;
}