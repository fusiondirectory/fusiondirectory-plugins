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

class supannEtuElementPedagogique extends simplePlugin
{
  static function plInfo (): array
  {
    return [
      'plShortName'   => _('SupAnn EtuElementPedagogique'),
      'plDescription' => _('SupAnn EtuElementPedagogique'),
      'plObjectClass' => ['fdSupannEtuElementPedagogique'],
      'plFilter'      => '(objectClass=fdSupannEtuElementPedagogique)',
      'plObjectType'  => [
        'supannEtuElementPedagogique' => [
          'name'         => _('SupAnn EtuElementPedagogique'),
          'description'  => _('SupAnn EtuElementPedagogique'),
          'ou'           => get_ou('SupannEtuElementPedagogiqueRDN'),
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
        'name'  => _('Supann EtuElementPedagogique'),
        'attrs' => [
          new BaseSelectorAttribute(get_ou('SupannEtuElementPedagogiqueRDN')),
          new StringAttribute(
            _('Name'), _('The name of this Supann EtuElementPedagogique'),
            'fdSupannName', TRUE, '', '', '/^{.+?}.+$/', '{PREFIX}VALUE'
          ),
          new StringAttribute(
            _('Label'), _('The label of this Supann EtuElementPedagogique'),
            'fdSupannLabel', TRUE
          ),
          new StringAttribute(
            _('Description'), _('The description explaining this Supann EtuElementPedagogique'),
            'description', FALSE
          ),
        ],
      ],
    ];
  }
}
