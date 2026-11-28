/* SPDX-License-Identifier: LGPL-2.1-or-later */

#define _GNU_SOURCE

#include <glib.h>
#include <glib/gstdio.h>
#include <unistd.h>

#include "filechooser-initial-folder.h"

static char *directory;
static char *filename;
static char *file_link;
static char *directory_link;

static void
assert_initial_folder (const char *path,
                       const char *expected)
{
  g_autofree char *folder = file_chooser_initial_folder (path);
  g_assert_cmpstr (folder, ==, expected);
}

static void
test_directory (void)
{
  g_autofree char *with_slash = g_strconcat (directory, "/", NULL);
  assert_initial_folder (directory, directory);
  assert_initial_folder (with_slash, with_slash);
  assert_initial_folder (directory_link, directory_link);
}

static void
test_file (void)
{
  /* Regression: a portal document ID for a saved file becomes a file path
   * in current_folder. The next download may have a different filename.
   */
  assert_initial_folder (filename, directory);
  assert_initial_folder (file_link, directory);
}

static void
test_missing_path (void)
{
  g_autofree char *missing = g_build_filename (directory, "missing", NULL);
  assert_initial_folder (missing, missing);
}

int
main (int argc, char **argv)
{
  g_autoptr(GError) error = NULL;
  int result;

  g_test_init (&argc, &argv, NULL);
  directory = g_dir_make_tmp ("portal-folder-test-XXXXXX", &error);
  g_assert_no_error (error);
  filename = g_build_filename (directory, "previous 'file' $ 雪.patch", NULL);
  file_link = g_build_filename (directory, "file-link", NULL);
  directory_link = g_build_filename (directory, "directory-link", NULL);
  g_assert_true (g_file_set_contents (filename, "", 0, &error));
  g_assert_no_error (error);
  g_assert_cmpint (symlink (filename, file_link), ==, 0);
  g_assert_cmpint (symlink (directory, directory_link), ==, 0);

  g_test_add_func ("/filechooser/initial-folder/directory", test_directory);
  g_test_add_func ("/filechooser/initial-folder/file", test_file);
  g_test_add_func ("/filechooser/initial-folder/missing", test_missing_path);
  result = g_test_run ();

  g_assert_cmpint (g_unlink (file_link), ==, 0);
  g_assert_cmpint (g_unlink (directory_link), ==, 0);
  g_assert_cmpint (g_unlink (filename), ==, 0);
  g_assert_cmpint (g_rmdir (directory), ==, 0);
  g_free (file_link);
  g_free (directory_link);
  g_free (filename);
  g_free (directory);

  return result;
}
