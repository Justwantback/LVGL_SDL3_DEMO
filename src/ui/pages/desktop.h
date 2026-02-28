#ifndef __UI_PAGE_DESKTOP_H__
#define __UI_PAGE_DESKTOP_H__


#ifdef __cplusplus
extern "C" {
#endif
#include "page.h"
#include "comps.h"

typedef struct ui_desktop_page{
    ui_page_t page;
    ui_component_t *status_bar;
}ui_desktop_page_t;







#ifdef __cplusplus
}
#endif

#endif
