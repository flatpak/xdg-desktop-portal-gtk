/* SPDX-License-Identifier: LGPL-2.1-or-later */

#ifndef FILECHOOSER_INITIAL_FOLDER_H
#define FILECHOOSER_INITIAL_FOLDER_H

#include <glib.h>

static inline char *
file_chooser_initial_folder (const char *path)
{
  /* The document portal can resolve current_folder to an exported file.
   * GTK needs its containing directory, without changing current_name.
   */
  if (g_file_test (path, G_FILE_TEST_IS_REGULAR))
    return g_path_get_dirname (path);

  return g_strdup (path);
}

#endif
