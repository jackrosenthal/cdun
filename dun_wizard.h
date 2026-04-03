#ifndef DUN_WIZARD_H
#define DUN_WIZARD_H

/*
 * dun_wizard.h - Wizard-mode assignment support
 */

#include "dun_state.h"

/* Handle a unix-shell assignment line. Returns 1 if the line was handled. */
int dun_try_wizard_assign(struct game_state *s, const char *line);

#endif /* DUN_WIZARD_H */
