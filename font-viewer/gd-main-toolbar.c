/*
 * Copyright (c) 2011, 2012 Red Hat, Inc.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
 * or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public
 * License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program; if not, write to the Free Software Foundation,
 * Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * Author: Cosimo Cecchi <cosimoc@redhat.com>
 *
 */

#include "gd-main-toolbar.h"

#include <math.h>
#include <glib/gi18n.h>

struct _GdMainToolbarPrivate {
  GtkSizeGroup *size_group;
  GtkSizeGroup *vertical_size_group;

  GtkWidget *left_box;
  GtkWidget *title_label;
  GtkWidget *right_box;
};

G_DEFINE_TYPE_WITH_PRIVATE (GdMainToolbar, gd_main_toolbar, GTK_TYPE_TOOLBAR)

static void
gd_main_toolbar_dispose (GObject *obj)
{
  GdMainToolbar *self = GD_MAIN_TOOLBAR (obj);

  g_clear_object (&self->priv->size_group);
  g_clear_object (&self->priv->vertical_size_group);

  G_OBJECT_CLASS (gd_main_toolbar_parent_class)->dispose (obj);
}

static GtkSizeGroup *
get_vertical_size_group (GdMainToolbar *self)
{
  GtkSizeGroup *retval;
  GtkWidget *dummy;
  GtkToolItem *container;

  dummy = gtk_entry_new ();
  container = gtk_tool_item_new ();
  gtk_widget_set_no_show_all (GTK_WIDGET (container), TRUE);
  gtk_container_add (GTK_CONTAINER (container), dummy);
  gtk_toolbar_insert (GTK_TOOLBAR (self), container, -1);

  retval = gtk_size_group_new (GTK_SIZE_GROUP_VERTICAL);
  gtk_size_group_add_widget (retval, dummy);

  return retval;
}

static void
gd_main_toolbar_constructed (GObject *obj)
{
  GdMainToolbar *self = GD_MAIN_TOOLBAR (obj);
  GtkToolbar *tb = GTK_TOOLBAR (obj);
  GtkToolItem *left_group;
  GtkToolItem *center_group;
  GtkToolItem *right_group;

  G_OBJECT_CLASS (gd_main_toolbar_parent_class)->constructed (obj);

  self->priv->vertical_size_group = get_vertical_size_group (self);

  /* left section */
  left_group = gtk_tool_item_new ();
  gtk_toolbar_insert (tb, left_group, -1);
  gtk_size_group_add_widget (self->priv->vertical_size_group, GTK_WIDGET (left_group));

  /* left button group */
  self->priv->left_box = gtk_hbox_new (FALSE, 4);
  gtk_container_add (GTK_CONTAINER (left_group), self->priv->left_box);

  /* center section */
  center_group = gtk_tool_item_new ();
  gtk_tool_item_set_expand (center_group, TRUE);
  gtk_toolbar_insert (tb, center_group, -1);
  self->priv->title_label = gtk_label_new (NULL);
  gtk_label_set_ellipsize (GTK_LABEL (self->priv->title_label), PANGO_ELLIPSIZE_END);
  gtk_container_add (GTK_CONTAINER (center_group), self->priv->title_label);
  gtk_size_group_add_widget (self->priv->vertical_size_group, GTK_WIDGET (center_group));

  /* right section */
  right_group = gtk_tool_item_new ();
  gtk_toolbar_insert (tb, right_group, -1);
  gtk_size_group_add_widget (self->priv->vertical_size_group, GTK_WIDGET (right_group));

  self->priv->right_box = gtk_hbox_new (FALSE, 4);
  gtk_container_add (GTK_CONTAINER (right_group), self->priv->right_box);

  self->priv->size_group = gtk_size_group_new (GTK_SIZE_GROUP_HORIZONTAL);
  gtk_size_group_add_widget (self->priv->size_group, GTK_WIDGET (left_group));
  gtk_size_group_add_widget (self->priv->size_group, GTK_WIDGET (right_group));
}

static void
gd_main_toolbar_init (GdMainToolbar *self)
{
  self->priv = gd_main_toolbar_get_instance_private (self);
}

static void
gd_main_toolbar_class_init (GdMainToolbarClass *klass)
{
  GObjectClass *oclass;

  oclass = G_OBJECT_CLASS (klass);
  oclass->constructed = gd_main_toolbar_constructed;
  oclass->dispose = gd_main_toolbar_dispose;
}

void
gd_main_toolbar_clear (GdMainToolbar *self)
{
  /* reset labels */
  gtk_label_set_text (GTK_LABEL (self->priv->title_label), "");

  /* clear all added buttons */
  gtk_container_foreach (GTK_CONTAINER (self->priv->left_box),
                         (GtkCallback) gtk_widget_destroy, self);
  gtk_container_foreach (GTK_CONTAINER (self->priv->right_box),
                         (GtkCallback) gtk_widget_destroy, self);
}

/**
 * gd_main_toolbar_set_labels:
 * @self:
 * @primary: (allow-none):
 * @detail: (allow-none):
 *
 */
void
gd_main_toolbar_set_labels (GdMainToolbar *self,
                            const gchar *primary,
                            const gchar *detail)
{
  gchar *text = NULL;

  if (primary != NULL)
    {
      if (detail != NULL)
        text = g_markup_printf_escaped ("<b>%s</b> %s", primary, detail);
      else
        text = g_markup_printf_escaped ("<b>%s</b>", primary);
    }

  if (text == NULL)
    {
      gtk_label_set_markup (GTK_LABEL (self->priv->title_label), "");
      gtk_widget_hide (self->priv->title_label);
    }
  else
    {
      gtk_label_set_markup (GTK_LABEL (self->priv->title_label), text);
      gtk_widget_show (self->priv->title_label);
    }

  g_free (text);
}

GtkWidget *
gd_main_toolbar_new (void)
{
  return g_object_new (GD_TYPE_MAIN_TOOLBAR, NULL);
}

/**
 * gd_main_toolbar_add_button:
 * @self:
 * @icon_name: (allow-none):
 * @label: (allow-none):
 * @pack_start:
 *
 * Returns: (transfer none):
 */
GtkWidget *
gd_main_toolbar_add_button (GdMainToolbar *self,
                            const gchar *icon_name,
                            const gchar *label,
                            gboolean pack_start)
{
  GtkWidget *button;

  if (icon_name != NULL)
    {
      GtkWidget *w;
      button = gtk_button_new ();
      w = gtk_image_new_from_icon_name (icon_name, GTK_ICON_SIZE_MENU);
      gtk_widget_show (w);
      gtk_container_add (GTK_CONTAINER (button), w);
      if (label != NULL)
        gtk_widget_set_tooltip_text (button, label);
    }
  else if (label != NULL)
    {
      button = gtk_button_new_with_label (label);
    }
  else
    {
      button = gtk_button_new ();
    }

  gd_main_toolbar_add_widget (self, button, pack_start);

  gtk_widget_show_all (button);

  return button;
}

/**
 * gd_main_toolbar_add_widget:
 * @self:
 * @widget:
 * @pack_start:
 *
 */
void
gd_main_toolbar_add_widget (GdMainToolbar *self,
                            GtkWidget *widget,
                            gboolean pack_start)
{
  (pack_start ? gtk_box_pack_start : gtk_box_pack_end)
    (GTK_BOX (pack_start ? self->priv->left_box : self->priv->right_box),
     widget, FALSE, FALSE, 0);
}
