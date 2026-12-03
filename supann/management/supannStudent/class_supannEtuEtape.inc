<?php
/*
  This code is part of FusionDirectory (http://www.fusiondirectory.org/)

  Copyright (C) 2026  FusionDirectory

  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program; if not, write to the Free Software
  Free Software Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA.
*/

class supannEtuEtape extends simplePlugin
{
  static function plInfo (): array
  {
    return [
      'plShortName'   => _('SupAnn EtuEtape'),
      'plDescription' => _('SupAnn EtuEtape'),
      'plObjectClass' => ['fdSupannEtuEtape'],
      'plFilter'      => '(objectClass=fdSupannEtuEtape)',
      'plObjectType'  => [
        'supannEtuEtape' => [
          'name'         => _('SupAnn EtuEtape'),
          'description'  => _('SupAnn EtuEtape'),
          'ou'           => get_ou('SupannEtuEtapeRDN'),
          'icon'         => 'geticon.php?context=applications&icon=supann-entite&size=16',
          'mainAttr'     => 'fdSupannName',
        ],
      ],
      'plSearchAttrs'  => ['description', 'fdSupannName', 'fdSupannLabel'],
      'plProvidedAcls' => parent::generatePlProvidedAcls(static::getAttributesInfo(), TRUE),
    ];
  }

  static function getAttributesInfo (): array
  {
    return [
      'main' => [
        'name'  => _('Supann EtuEtape'),
        'attrs' => [
          new BaseSelectorAttribute(get_ou('SupannEtuEtapeRDN')),
          new StringAttribute(
            _('Name'), _('The name of this Supann EtuEtape'),
            'fdSupannName', TRUE, '', '', '/^{.+?}.+$/', '{PREFIX}VALUE'
          ),
          new StringAttribute(
            _('Label'), _('The label of this Supann EtuEtape'),
            'fdSupannLabel', TRUE
          ),
          new StringAttribute(
            _('Description'), _('The description explaining this Supann EtuEtape'),
            'description', FALSE
          ),
        ],
      ],
    ];
  }
}
