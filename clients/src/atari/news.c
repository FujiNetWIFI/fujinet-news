#include <stdlib.h>
#include <string.h>
#include "fujinet-network.h"
#include "news.h"
#include "strings.h"

/* t=cr: a carriage return after each field, while the text keeps its own line feeds */
#define API             "N:https://fujinet.online/8bitnews/news.php?t=cr"
#define FIELD_END       0x0D
#define LINE_FEED       0x0A

/* An article is asked for as pages of one long line. The buffer also has to hold its title,
   date, source and page number. */
#define FIELDS_SIZE     512
#define MIN_PART        1000
#define MAX_PART        8000

const char *const categories[CATEGORIES] = {
    "top", "world", "science", "business", "technology", "health", "entertainment",
    "politics", "sports"
};

struct headline headlines[ITEMS];
unsigned char headline_count;
unsigned list_page, list_pages;
struct article article;

static char *buffer;
static unsigned buffer_size;
static unsigned part_size;       /* what is left of it for an article's text */
static char url[128];
static char message[40];
static char *next;              /* the field to read */
static const char bad_reply[] = "The server's reply makes no sense";

unsigned char news_init(void) {
    size_t size = _heapmaxavail();

    if (size > MAX_PART + FIELDS_SIZE)
        size = MAX_PART + FIELDS_SIZE;
    if (size < MIN_PART + FIELDS_SIZE)
        return 0;
    /* malloc needs some of it for itself */
    size -= 16;
    buffer_size = size;
    buffer = malloc(size);
    news_lend(0);
    return buffer != 0;
}

void *news_lend(unsigned size) {
    part_size = buffer_size - size - FIELDS_SIZE;
    return buffer + buffer_size - size;
}

/* Take the text up to an end character. At the end of the buffer it is empty. */
static char *field(char end) {
    char *start = next;

    while (*next && *next != end)
        ++next;
    if (*next)
        *next++ = 0;
    return start;
}

/* "3/14" */
static void read_pages(char *pages, unsigned *page, unsigned *of) {
    char *slash = strchr(pages, '/');

    *page = atoi(pages);
    *of = slash ? atoi(slash + 1) : 0;
}

/* Get url into the buffer, with a 0 after it */
static const char *fetch(void) {
    int length = -1;
    unsigned char error;

    spinning = 1;
    error = network_open(url, OPEN_MODE_HTTP_GET, OPEN_TRANS_NONE);
    if (error == FN_ERR_OK) {
        length = network_read(url, (uint8_t *)buffer, part_size + FIELDS_SIZE - 1);
        if (length < 0)
            error = -length;
    }
    network_close(url);
    spinning = 0;
    if (length < 0) {
        put_number(put(message, "Network error "), error);
        return message;
    }
    buffer[length] = 0;
    next = buffer;
    if (length == 0)
        return "The server sent nothing";
    if (strncmp(buffer, "ERROR", 5) == 0)
        return field(FIELD_END);
    return 0;
}

const char *get_headlines(unsigned char category, unsigned page) {
    const char *error;
    char *end;
    struct headline *item = headlines;

    end = put(put(url, API "&l=7&c="), categories[category]);
    put_number(put(end, "&p="), page);
    error = fetch();
    headline_count = 0;
    if (error)
        return error;
    read_pages(field(FIELD_END), &list_page, &list_pages);
    if (list_pages == 0)
        return bad_reply;
    while (*next && headline_count != ITEMS) {
        item->id = field('|');
        item->date = field('|');
        item->title = field(FIELD_END);
        ++item;
        ++headline_count;
    }
    return headline_count ? 0 : "No headlines";
}

/* Make paragraphs of the article's text: one '\n' between them, and one space between words.
   It only gets shorter, so it can stay where it is. */
static void tidy(char *text) {
    char *to = text;
    char gap = 0, c;

    for (; (c = *text) != 0; ++text) {
        if (c == LINE_FEED) {
            gap = '\n';
        } else if (c <= ' ') {
            if (!gap)
                gap = ' ';
        } else if (c < 0x7F) {
            if (gap && to != article.text)
                *to++ = gap;
            gap = 0;
            *to++ = c;
        }
    }
    *to = 0;
}

const char *get_article(const char *id, unsigned part) {
    const char *error;
    char *end;

    end = put_number(put(url, API "&ps="), part_size);
    end = put(put(end, "x1&a="), id);
    put_number(put(end, "&p="), part);
    error = fetch();
    if (error)
        return error;
    article.title = field(FIELD_END);
    article.date = field(FIELD_END);
    article.source = field(FIELD_END);
    read_pages(field(FIELD_END), &article.part, &article.parts);
    if (article.parts == 0)
        return bad_reply;
    article.text = field(FIELD_END);
    tidy((char *)article.text);
    return *article.text ? 0 : "This article is empty";
}
