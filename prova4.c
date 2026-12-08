#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <malloc.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <gtk/gtk.h>
#define RESET   "\033[0m"
#define BLACK   "\033[30m"      /* Black */
#define RED     "\033[31m"      /* Red */
#define GREEN   "\033[32m"      /* Green */
#define YELLOW  "\033[33m"      /* Yellow */
#define BLUE    "\033[34m"      /* Blue */
#define MAGENTA "\033[35m"      /* Magenta */
#define CYAN    "\033[36m"      /* Cyan */
#define WHITE   "\033[37m"      /* White */

#define NMED 14

char turnim[31][14];
char turnip[31][14];
char errori[31];

char *mesi[] =
{
"gen",
"feb",
"mar",
"apr",
"mag",
"giu",
"lug",
"ago",
"set",
"ott",
"nov",
"dic"
};

int dmesi[] = {31,28,31,30,31,30,31,31,30,31,30,31};

int is_leap_year(int year)
{
	return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

int days_in_month(int year, int month)
{
	if(month == 2)
		return is_leap_year(year) ? 29 : 28;
	if(month == 4 || month == 6 || month == 9 || month == 11)
		return 30;
	return 31;
}

/*
la prima riga della matrice è in realtà l'ultima della tabII per rispettare l'indice che parte da 0
*/

int tb2[][7] =
{
{1,2,3,4,5,6,0},
{2,3,4,5,6,0,1},
{3,4,5,6,0,1,2},
{4,5,6,0,1,2,3},
{5,6,0,1,2,3,4},
{6,0,1,2,3,4,5},
{0,1,2,3,4,5,6},
};

int tb3[] = {6,0,1,2,3,4,5};

char *giorni[] =
{
"DOM",
"lun",
"mar",
"mer",
"gio",
"ven",
"SAB"
};

int fest[12][4] =
{
{1,6,0,0},
{0,0,0,0},
{0,0,0,0},
{25,0,0,0},
{1,0,0,0},
{2,0,0,0},
{0,0,0,0},
{15,0,0,0},
{0,0,0,0},
{0,0,0,0},
{1,0,0,0},
{6,8,25,26}
};

char gfest[] =
{
"FES"
};

char *mes[] =
{
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
"",
""
};

/* elenco medici
con elenco delle relative abilità

n = notte
g = guardia
R = reparto
a = ambulatorio
p = pomeriggio
t = stroke
u = uva
d = doppler
c = cefalee
v = cerebrovascolare
S = sm
o = oncologia
P = parkinson
N = neuromuscolare
m = emg
e = epilessia
b = tossina


*/



struct activity {
	char id[2];
	int altro;
	char name[32];
	int init;       /* giorno settimana in cui inizia */
	int length;     /* quanti giorni dura */
	char when[2];   /* M = mattina - P = pomeriggio */
	int who;        /* 1 per 1 medico - 2 se 2 medici */
	struct activity *next;
};

struct medico {
	int id;
	char name[15];
	char cap[15];
	int guardie;
	int notti;
	int g_fest;
	int r_fest;
	int n_fest;
	struct medico *next;
	struct desidero *iwant;
};

struct desidero {
	char ferie[40];
	char congre[20];
	char riposi[20];
	char mattine[20];
	char pome[20];
	char notti[20];
	struct des_amb *amb;
};

struct des_amb {
	char amb[1];
	char day[10];
	struct des_amb *next;
};

struct err {
	char noghesta[2];
	int giorno;
	struct err *next;
};

struct current *medico;

struct err *erur;

int cursor; /* numero medico corrente */

int get_day(int dnum)
{
int year, month, q, m, k, j, h;

year = dnum / 100;
month = dnum % 100;
q = 1;
m = month;

if(m < 3) {
	m += 12;
	year--;
}
j = year / 100;
k = year % 100;
h = (q + (13 * (m + 1)) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;

switch(h) {
	case 0: return 6; /* sabato */
	case 1: return 0; /* domenica */
	case 2: return 1;
	case 3: return 2;
	case 4: return 3;
	case 5: return 4;
	case 6: return 5;
}
return 0;
}

int check_date(const char *data)
{
char mese[4];
const char *dash;
char year_text[5];
int x, month = 0, year = 0, year_length;

dash = strchr(data, '-');
if(dash == NULL || dash - data != 3)
	return(0);

strncpy(mese, data, 3);
mese[3] = '\0';
year_text[0] = '\0';
strncpy(year_text, dash + 1, 4);
year_text[4] = '\0';
year_length = strlen(dash + 1);

if(year_length != 2 && year_length != 4)
	return(0);
for(x = 0; x < year_length; x++)
	if(!isdigit((unsigned char)(dash + 1)[x]))
		return(0);

year = atoi(dash + 1);
if(year_length == 2)
	year += 2000;
if(year < 1 || year > 9999)
	return(0);

for(x = 0;x < 12;x++)
	if(strcmp(mese,mesi[x]) == 0)
		month = x + 1;

if(month == 0)
	return(0);

return(year * 100 + month);
return(0);
}

void build_month(int day, int dnum)
{
int month,x,y,year;

year = dnum / 100;
month = dnum % 100 - 1;
    for(x = 0;x < 4;x++) {
        if((fest[month][x]) != 0) {
	    y = fest[month][x] - 1;
            mes[y] = gfest;
        };
    };
/*
 "x" viene inizializzato con il primo giorno del mese che viene passato alla funzione con la variabile "day"
*/
    x = day,y = 0;
    do {
        if(x == 7)
        	x = 0;
	if(mes[y] != gfest)
	        mes[y] = giorni[x];
	++y;
	++x;
    } while(y < days_in_month(year, month + 1));
return;
}

static int read_token(FILE *file, char *buffer, size_t size)
{
	size_t length = 0;
	int ch, too_long = 0;

	do {
		ch = fgetc(file);
	} while(ch != EOF && isspace((unsigned char)ch));
	if(ch == EOF)
		return ferror(file) ? -1 : 0;

	do {
		if(length + 1 < size)
			buffer[length++] = (char)ch;
		else
			too_long = 1;
		ch = fgetc(file);
	} while(ch != EOF && !isspace((unsigned char)ch));
	buffer[length] = '\0';

	if(ferror(file) || too_long)
		return -1;
	return 1;
}

static int read_token_into(FILE *file, char *destination, size_t size)
{
	char token[64];
	int result = read_token(file, token, sizeof(token));

	if(result != 1)
		return result;
	if(strlen(token) >= size)
		return -1;
	strcpy(destination, token);
	return 1;
}

static int read_integer(FILE *file, int *value)
{
	char token[64], *end;
	long parsed;
	int result = read_token(file, token, sizeof(token));

	if(result != 1)
		return result;
	errno = 0;
	parsed = strtol(token, &end, 10);
	if(errno == ERANGE || end == token || *end != '\0' ||
		parsed < INT_MIN || parsed > INT_MAX)
		return -1;
	*value = (int)parsed;
	return 1;
}

static void free_activity_list(struct activity *activity)
{
	while(activity != NULL) {
		struct activity *next = activity->next;
		free(activity);
		activity = next;
	}
}

static int wait_for_enter(void)
{
	int ch;

	printf("Premi Invio per continuare...");
	fflush(stdout);
	do {
		ch = getchar();
	} while(ch != '\n' && ch != EOF);
	return ch != EOF;
}

int menu()
{
	int scelta = 0, result;

	while(scelta == 0) {
		printf("\033[2J\033[H");
		printf("1 - Controlla elenco medici\n");
		printf("2 - Prepara mese\n");
		printf("3 - Stampa mese\n");
		printf("4 - Prepara turni\n");
		printf("9 - Esci\n\n");
		printf("scegli: ");
		result = read_integer(stdin, &scelta);
		if(result == 0)
			return 9;
		if(result < 0) {
			printf("Scelta non valida\n");
			scelta = 0;
		}
	}
	return scelta;
}

void elenco_medici(struct medico *doc)
{
	int x = 0;

	do {
		printf("id = %d\n",doc->id);
		printf("name = %s\n",doc->name);
		printf("cap = %s\n",doc->cap);
		doc = doc->next;
		printf("next = %s\n",doc->name);
	} while(++x < 14);
	wait_for_enter();
}

struct activity *lavura2(FILE *fatt)
{
	char token[64];
	int result;
	struct activity *activity, *activities = NULL;

	if(fatt == NULL)
		return NULL;
	do {
		result = read_token(fatt, token, sizeof(token));
		if(result != 1) {
			fprintf(stderr, "Formato non valido in attivita.txt\n");
			return NULL;
		}
	} while(strcmp(token, "---") != 0);

	result = read_token(fatt, token, sizeof(token));
	if(result != 1) {
		fprintf(stderr, "Formato non valido in attivita.txt\n");
		return NULL;
	}
	while(strcmp(token, "*-*") != 0) {
		activity = calloc(1, sizeof(*activity));
		if(activity == NULL) {
			perror("calloc");
			free_activity_list(activities);
			return NULL;
		}
		if(strlen(token) >= sizeof(activity->id)) {
			free(activity);
			goto invalid_activity_file;
		}
		strcpy(activity->id, token);
		if(read_integer(fatt, &activity->altro) != 1 ||
			read_token_into(fatt, activity->name, sizeof(activity->name)) != 1 ||
			read_integer(fatt, &activity->init) != 1 ||
			read_integer(fatt, &activity->length) != 1 ||
			read_token_into(fatt, activity->when, sizeof(activity->when)) != 1 ||
			read_integer(fatt, &activity->who) != 1) {
			free(activity);
			goto invalid_activity_file;
		}
		activity->altro = activity->altro != 0;
		activity->next = activities;
		activities = activity;

		result = read_token(fatt, token, sizeof(token));
		if(result != 1)
			goto invalid_activity_file;
		if(strcmp(token, "---") == 0) {
			result = read_token(fatt, token, sizeof(token));
			if(result != 1)
				goto invalid_activity_file;
		}
	}
	return activities;

invalid_activity_file:
	fprintf(stderr, "Formato non valido in attivita.txt\n");
	free_activity_list(activities);
	return NULL;
}

struct medico *dutur2()
{
	FILE *fatt;
	char token[64];
	int c = 13;
	int result;
	struct medico *doc, *prosim = NULL, *first = NULL;

	fatt = fopen("medici.txt","r");
	if(fatt == NULL) {
		perror("medici.txt");
		return NULL;
	}
	result = read_token(fatt, token, sizeof(token));
	while(result == 1 && strcmp(token, "*-*") != 0) {
		doc = calloc(1, sizeof(*doc));
		if(doc == NULL) {
			perror("calloc");
			goto invalid_medici_file;
		}
		if(c < 0 || strlen(token) >= sizeof(doc->name)) {
			free(doc);
			goto invalid_medici_file;
		}
		doc->id = c--;
		strcpy(doc->name, token);
		if(read_token_into(fatt, doc->cap, sizeof(doc->cap)) != 1 ||
			read_token(fatt, token, sizeof(token)) != 1) {
			free(doc);
			goto invalid_medici_file;
		}
		doc->next = prosim;
		prosim = doc;
		if(first == NULL)
			first = doc;
		if(strcmp(token, "---") == 0)
			result = read_token(fatt, token, sizeof(token));
		else
			result = 1;
	}
	if(result != 1 || first == NULL)
		goto invalid_medici_file;

	first->next = doc;
	fclose(fatt);
	return doc;

invalid_medici_file:
	fprintf(stderr, "Formato non valido in medici.txt\n");
	while(prosim != NULL) {
		doc = prosim->next;
		free(prosim);
		prosim = doc;
	}
	fclose(fatt);
	return NULL;
}

struct medico *panta_rei(struct medico *current)
{

	current = current->next;
	cursor = current->id;
	return(current);	
}

int catel(struct medico *current,struct activity *todo, int x, int var)
{
	char *p;
	int c,u;

	c = todo->id[0];
	p = strchr(current->cap,c);
	if(p == NULL)
		return(1);
	else {
		if(x > 0)								/* controlla che non sia il primo giorno del mese */
			if(turnim[x - 1][current->id] == 'n')
				return(1);
		for(u = x;u < x + var;u++) {
			if(todo->when[0] == 'M')
				if(turnim[u][current->id] != ' ')
					return(1);
			if(todo->when[0] == 'P')
				if(turnip[u][current->id] != ' ')
					return(1);
			if(todo->id[0] == 'n')
				if((x + 1) < 31)
					if(turnim[x + 1][current->id] != ' ')
						return(1);
		}
	}
	return(0);
}

int check_guardie(struct medico *current)
{
	struct medico *scelto;
	int g;

	scelto = current;
	g = current->guardie;
	while((current = current->next) != NULL)
		if(current->guardie < g)
			return(1);
	return(0);
}

int vardafest(struct activity *todo, int x)
{
	if(((strcmp(mes[x],"FES")) == 0) || (strcmp(mes[x],"SAB") == 0) || (strcmp(mes[x],"DOM") == 0))
		if((todo->id[0] == 'r') || (todo->id[0] == 'R'))
			return(-1);
		else if(todo->id[0] == 't')
			return (-1);
	else
		return(0);
}

struct err *track(struct activity *todo, int x)
{
	struct err *errore,*bup;

	bup = erur;
	while(erur != NULL && erur->next != NULL)
	{
		erur = erur->next;
	}
	errore = malloc(sizeof(struct err));
	errore->noghesta[0] = todo->id[0];
	errore->giorno = x;
	errore->next = NULL;
	if(erur == NULL)
		erur = errore;
	else
		erur->next = errore;
	return(bup);
}

void ciapa_chi(int dnum, struct medico *current, struct activity *todo)
{
	char firstday[4],c[2];
	int month,year,x,z,y,temp,var,num,buf,buf2,result;
	struct medico *first;

	first = current;
	switch(todo->init)
	{
		case 0:
			strcpy(firstday,"lun");
			break;
		case 1:
			strcpy(firstday,"mar");
			break;
		case 2:
			strcpy(firstday,"mer");
			break;
		case 3:
			strcpy(firstday,"gio");
			break;
		case 4:
			strcpy(firstday,"ven");
			break;
	}
	month = dnum % 100;
	year = dnum / 100;
	var = num = 0;
/*	printf("month = %d\n",month); */
	for(x = 0;x < days_in_month(year, month);x++) {
		if(var == 0) {
   			result = strcmp(firstday,mes[x]);             /* cerca il primo giorno dell'attività */
   			if(todo->init == -1)                          /* se l'attività è presente sempre e non inizia in un giorno specifico */
   				result = 0;
			if(todo->id[0] == 'a') {
				if((strcmp(mes[x],"SAB")) == 0)
					result = 1;
				else if((strcmp(mes[x],"DOM")) == 0)
					result = 1;
				else if((strcmp(mes[x],"FES")) == 0)
					result = 1;
			}
			if(result == 0) {
				num = todo->who;							/* numero di medici per una attività */
				var = todo->length; 							/* imposta la lunghezza del periodo dell'attività */
				if((x + todo->length) > days_in_month(year, month))                        /* controllo per l'ultimo giorno del mese */
						var = days_in_month(year, month) - x;
				buf = var;
				buf2 = x;
			}	
		}
		if(num > 0) {
			z = 0;
			do {
				result = catel(current,todo,x,var);          /*cerca il medico adatto e controlla se è libero*/
				if(result == 1) {
					current = current->next;
					++z;
				}
				if(z > NMED*2) {
					erur = track(todo,x);
					break;
				}
			} while(result == 1);
		}
		if(result == 0) {
			if((vardafest(todo,x)) == -1)			/*controlla che il giro non prosegua nei festivi*/
				++x;
			else {
				if((strcmp(todo->when,"P")) != 0) {
					turnim[x][current->id] = todo->id[0];
					if(todo->altro == FALSE)            /* FALSE se pome deve essere libero */
						turnip[x][current->id] = '*';
				}
				else {
					turnip[x][current->id] = todo->id[0];
					if(todo->altro == FALSE)            /* FALSE se matt deve essere libera */
						turnim[x][current->id] = '*';
				}
				if(x + 1 < days_in_month(year, month)) {
					if(todo->id[0] == 'n') {
						turnim[x + 1][current->id] = 's';
						turnip[x + 1][current->id] = '*';	
					}
				}
			}
			if(--var == 0) {
				if(--num == 0)
					current = current->next;
				else {
					var = buf;
					if(buf2 > 0)
						x = --buf2;
				}
			}
		}
	}
}

void print_shift_table(int dnum)
{
struct medico *current, *first;
struct activity *todo;
FILE *fatt;
int x, y, year, month, days;

first = current = dutur2();
if(first == NULL)
	return;

fatt = fopen("attivita.txt","r");
if(fatt == NULL)
	return;
todo = lavura2(fatt);
fclose(fatt);
if(todo == NULL)
	return;

cursor = 0;
for(x = 0;x < 31;x++) {
	for(y = 0;y < 14;y++) {
		turnim[x][y] = ' ';
		turnip[x][y] = ' ';
		errori[x] = ' ';
	}
}
erur = NULL;
do {
	current = first;
	ciapa_chi(dnum,current,todo);
	todo = todo->next;
} while(todo != NULL);

year = dnum / 100;
month = dnum % 100;
days = days_in_month(year, month);

printf("%s %d\n\n",mesi[month - 1],year);
printf("Giorno  Sett |");
current = first;
for(y = 0;y < 14;y++) {
	printf(" %-3.3s |",current->name);
	current = current->next;
}
printf("\n");
printf("--------------");
for(y = 0;y < 14;y++)
	printf("------");
printf("\n");

for(x = 0;x < days;x++) {
	printf("%-6d %-3.3s |",x + 1,mes[x]);
	for(y = 0;y < 14;y++)
		printf(" %2c%c |",turnim[x][y],turnip[x][y]);
	printf("\n");
}
}

int run_cli(int argc, char *argv[])
{
int dnum, day1, year, month, days, x, y;
struct medico *first, *current;

if(argc == 2 && strcmp(argv[1],"--medici") == 0) {
	first = dutur2();
	current = first;
	if(current == NULL) {
		printf("Impossibile aprire medici.txt\n");
		return(1);
	}
	do {
		printf("%d - %s\n",current->id,current->name);
		current = current->next;
	} while(current != NULL && current != first);
	return(0);
}

if(argc == 3 && (strcmp(argv[1],"--mese") == 0 || strcmp(argv[1],"--turni") == 0)) {
	dnum = check_date(argv[2]);
	if(dnum == 0) {
		printf("Formato data errato. Usare es. gen-2026\n");
		return(1);
	}

day1 = get_day(dnum);
year = dnum / 100;
month = dnum % 100;
for(x = 0;x < 31;x++)
	mes[x] = "";
build_month(day1,dnum);

if(strcmp(argv[1],"--mese") == 0) {
	days = days_in_month(year,month);
	printf("%s %d\n",mesi[month - 1],year);
	for(x = 0;x < days;x++)
		printf("%d\t%s\n",x + 1,mes[x]);
	return(0);
}

print_shift_table(dnum);
return(0);
}

return(-1);
}

typedef struct {
	GtkWidget *date_entry;
	GtkTextBuffer *output_buffer;
} GuiState;

typedef struct {
	GuiState *state;
	gchar *command;
} GuiAction;

static gchar *program_path;
static gchar *program_directory;

static void set_gui_output(GuiState *state, const gchar *text)
{
	gtk_text_buffer_set_text(state->output_buffer, text, -1);
}

static void free_gui_action(gpointer data)
{
	GuiAction *action = data;
	g_free(action->command);
	g_free(action);
}

static void on_action_clicked(GtkButton *button, gpointer user_data)
{
	GuiAction *action = g_object_get_data(G_OBJECT(button), "gui-action");
	const gchar *date = gtk_editable_get_text(GTK_EDITABLE(action->state->date_entry));
	gchar *child_argv[4] = { program_path, action->command, NULL, NULL };
	gchar *stdout_text = NULL, *stderr_text = NULL;
	gint wait_status;
	GError *error = NULL;
	GString *output;

	(void)user_data;
	if(strcmp(action->command, "--medici") != 0) {
		if(check_date(date) == 0) {
			set_gui_output(action->state,
				"Formato data non valido. Usa il formato gen-2026.");
			return;
		}
		child_argv[2] = g_strdup(date);
	}

	if(!g_spawn_sync(program_directory, child_argv, NULL, G_SPAWN_DEFAULT,
			NULL, NULL, &stdout_text, &stderr_text, &wait_status, &error)) {
		gchar *message = g_strdup_printf("Errore nell'avvio dell'operazione: %s",
			error->message);
		set_gui_output(action->state, message);
		g_free(message);
		g_error_free(error);
		g_free(child_argv[2]);
		return;
	}

	output = g_string_new(stdout_text != NULL ? stdout_text : "");
	if(stderr_text != NULL && stderr_text[0] != '\0') {
		if(output->len > 0)
			g_string_append_c(output, '\n');
		g_string_append(output, stderr_text);
	}
	if(!g_spawn_check_wait_status(wait_status, &error)) {
		if(output->len > 0)
			g_string_append_c(output, '\n');
		g_string_append_printf(output, "Operazione terminata con errore: %s",
			error->message);
		g_error_free(error);
	}
	if(output->len == 0)
		g_string_append(output, "Nessun risultato.");
	set_gui_output(action->state, output->str);

	g_string_free(output, TRUE);
	g_free(stdout_text);
	g_free(stderr_text);
	g_free(child_argv[2]);
}

static GtkWidget *add_action_button(GtkWidget *box, GuiState *state,
	const gchar *label, const gchar *command)
{
	GtkWidget *button = gtk_button_new_with_label(label);
	GuiAction *action = g_new0(GuiAction, 1);

	action->state = state;
	action->command = g_strdup(command);
	g_object_set_data_full(G_OBJECT(button), "gui-action", action, free_gui_action);
	g_signal_connect(button, "clicked", G_CALLBACK(on_action_clicked), NULL);
	gtk_box_append(GTK_BOX(box), button);
	return button;
}

static void activate_gui(GtkApplication *application, gpointer user_data)
{
	GuiState *state = g_new0(GuiState, 1);
	GtkWidget *window = gtk_application_window_new(application);
	GtkWidget *layout = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
	GtkWidget *title = gtk_label_new("Gestione turni");
	GtkWidget *date_row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
	GtkWidget *date_label = gtk_label_new("Mese e anno:");
	GtkWidget *actions = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
	GtkWidget *text_view = gtk_text_view_new();
	GtkWidget *scroll = gtk_scrolled_window_new();

	(void)user_data;
	gtk_window_set_title(GTK_WINDOW(window), "Gestione turni");
	gtk_window_set_default_size(GTK_WINDOW(window), 900, 650);
	gtk_widget_set_margin_top(layout, 16);
	gtk_widget_set_margin_bottom(layout, 16);
	gtk_widget_set_margin_start(layout, 16);
	gtk_widget_set_margin_end(layout, 16);

	gtk_label_set_xalign(GTK_LABEL(title), 0.0f);
	gtk_widget_add_css_class(title, "title-2");
	gtk_box_append(GTK_BOX(layout), title);

	gtk_label_set_xalign(GTK_LABEL(date_label), 0.0f);
	gtk_box_append(GTK_BOX(date_row), date_label);
	state->date_entry = gtk_entry_new();
	gtk_editable_set_text(GTK_EDITABLE(state->date_entry), "gen-2026");
	gtk_entry_set_placeholder_text(GTK_ENTRY(state->date_entry), "es. gen-2026");
	gtk_widget_set_hexpand(state->date_entry, TRUE);
	gtk_box_append(GTK_BOX(date_row), state->date_entry);
	gtk_box_append(GTK_BOX(layout), date_row);

	add_action_button(actions, state, "Elenco medici", "--medici");
	add_action_button(actions, state, "Prepara mese", "--mese");
	add_action_button(actions, state, "Prepara turni", "--turni");
	gtk_box_append(GTK_BOX(layout), actions);

	gtk_text_view_set_editable(GTK_TEXT_VIEW(text_view), FALSE);
	gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(text_view), FALSE);
	gtk_text_view_set_monospace(GTK_TEXT_VIEW(text_view), TRUE);
	state->output_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
	set_gui_output(state, "Scegli un'operazione per visualizzare i risultati.");
	gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), text_view);
	gtk_widget_set_vexpand(scroll, TRUE);
	gtk_box_append(GTK_BOX(layout), scroll);

	gtk_window_set_child(GTK_WINDOW(window), layout);
	g_object_set_data_full(G_OBJECT(window), "gui-state", state, g_free);
	gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[])
{
char data[15];
int x, y, dnum, day1, days, item, year;
struct medico *current, *first;
struct activity *todo;
FILE *fatt;
int cli_result = run_cli(argc,argv);

if(cli_result != -1)
	return(cli_result);

if(argc == 1) {
	GtkApplication *application;
	int status;

	program_path = g_canonicalize_filename(argv[0], NULL);
	program_directory = g_path_get_dirname(program_path);
	application = gtk_application_new("org.rbalg.programmi",
		G_APPLICATION_DEFAULT_FLAGS);
	g_signal_connect(application, "activate", G_CALLBACK(activate_gui), NULL);
	status = g_application_run(G_APPLICATION(application), argc, argv);
	g_object_unref(application);
	g_free(program_path);
	g_free(program_directory);
	return(status);
}

first = current = dutur2();
if(first == NULL)
	return 1;
while((item = menu()) != 9) {
	if(item == 1)
		elenco_medici(current);
	else if(item == 2) {
		dnum = 0;
		while(dnum == 0) {
			int result;

			printf("immetti mese e anno, es <gen-2026> ");
			result = read_token(stdin, data, sizeof(data));
			if(result == 0)
				return 0;
			if(result < 0) {
				printf("formato data errato\n");
				continue;
			}
			dnum = check_date(data);
			if (dnum == 0)
				printf("formato data errato\n");
		};
		printf("dnum = %d\n",dnum);
		day1 = get_day(dnum);
		printf("il primo giorno del mese selezionato è = %s\n",giorni[day1]);
		build_month(day1,dnum);
	}
	else if(item == 3) {
		for(x = 0;x < 31;x++)
			printf("%d %s\n",x + 1,mes[x]);
		wait_for_enter();
	}
	else if(item == 4) {
		fatt = fopen("attivita.txt","r");
		if(fatt == NULL) {
			perror("attivita.txt");
        	break;
		}
		todo = lavura2(fatt);
		fclose(fatt);
		if(todo == NULL)
			continue;
		cursor = 0;
		for(x = 0;x < 31;x++) {
			for(y = 0;y < 14;y++) {
				turnim[x][y] = ' ';
				turnip[x][y] = ' ';
				errori[x] = ' ';
			}
		}
		erur = NULL;
		do {
			current = first;
			printf("todo->name = %s\n",todo->name);
			ciapa_chi(dnum,current,todo);
			todo = todo->next;
			printf("todo->id = %s\n",todo->id);
		} while(todo != NULL);
		if(erur != NULL)
			printf("presenti errori!\n");
		printf("\t\t");
		current = first;
		for(y = 0;y < 14;y++) {
			printf("%c %.3s  ",124,current->name);    /* 124 è il codice per il trattino verticale */
			current = current->next;
			cursor = current->id;
		}
		printf("%c\n",124);
		year = dnum / 100;
		y = dnum % 100;
		days = days_in_month(year, y);
		for(x = 0;x < days;x++) {
			if(strcmp(mes[x],"SAB") == 0)
				printf("%s",RED);
			else if(strcmp(mes[x],"DOM") == 0)
				printf("%s",RED);
			else if(strcmp(mes[x],"FES") == 0)
				printf("%s",RED);
			else
				printf("%s",RESET);
			printf("%d\t  %s = ",x+1,mes[x]);
			for(y = 0;y < 14;y++) {
/*				
				if(turnim[x][y] == '\0')
					turnim[x][y] = ' ';
				else if(turnip[x][y] == '\0')
					turnip[x][y] = ' ';
*/
				printf("%c  %c%c  ",124,turnim[x][y],turnip[x][y]);

			}
			printf("%c\n",124);
/*
			if((current = current->next) == NULL)			
				break;			
*/
		}
		wait_for_enter();
	}
}
	return(0);
}

