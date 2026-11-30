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

class supannObjectCMSAppDomain extends simplePlugin
{
  static function plInfo (): array
  {
    return [
      'plShortName'   => _('SupAnn CMS AppDomains'),
      'plDescription' => _('SupAnn CMS AppDomains'),
      'plObjectClass' => ['fdSupannObjectCMSAppDomain'],
      'plFilter'      => '(objectClass=fdSupannObjectCMSAppDomain)',
      'plObjectType'  => [
        'supannObjectCMSAppDomain' => [
          'name'         => _('SupAnn CMS AppDomains'),
          'description'  => _('SupAnn CMS AppDomains'),
          'ou'           => get_ou('SupannCMSRDN'),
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
        'name'  => _('Supann CMS AppDomain'),
        'attrs' => [
          new BaseSelectorAttribute(get_ou('SupannCMSRDN')),
          new CharSeparatedCompositeAttribute(
            _('Domains for card applications'),
            'fdSupannName',
            [
              new StringAttribute(
                _('Option'), _('Attribute option to use, starting with x-'),
                'fdSupannCMSAppDomains_option', TRUE,
                '', '',
                '/^x-.+$/', 'x-biblio-xlsb'
              ),
              new StringAttribute(
                _('Domain'), _('Domain to use'),
                'fdSupannCMSAppDomains_domain', TRUE,
                '', '',
                '', 'xlsb.biblio.univ.example.com'
              ),
            ],
            ':',
            '',
            _('Card application domains')
          ),
          new StringAttribute(
            _('Label'), _('The label of this Supann CMS AppDomain'),
            'fdSupannLabel', TRUE,
            '', '',
            '', 'Mifare XLSB'
          ),
          new StringAttribute(
            _('Description'), _('The description explaining this Supann CMS AppDomain'),
            'description', FALSE
          ),
        ],
      ],
    ];
  }
}
