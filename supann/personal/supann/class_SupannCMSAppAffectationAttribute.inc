<?php
/*
  This code is part of FusionDirectory (http://www.fusiondirectory.org)

  Copyright (C) 2010-2012 Antoine Gallavardin
  Copyright (C) 2013-2020 FusionDirectory

  This program is free software; you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation; either version 2 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program; if not, write to the Free Software
  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA
*/

class SupannCMSAppAffectationAttribute extends SupannCompositeAttribute
{
  function __construct ($label, $description, $ldapName, $acl = '')
  {
    global $config;
    $types      = [];
    $typeLabels = [];

    // CMS Types
    $supannCMSTypes = supann::getSupannObjects(
      'fdSupannCMSRDN',
      'fdSupannObjectCMSType',
      'supannObjectCMSType'
    );

    // CMS Sources
    $supannCMSSources = supann::getSupannObjects(
      'fdSupannCMSRDN',
      'fdSupannObjectCMSSource',
      'supannObjectCMSSource'
    );

    foreach ($supannCMSTypes as $type => $label) {
      $types[]      = $type;
      $typeLabels[] = $label;
    }
    $attributes = [
      new SelectAttribute(
        _('Type'), _('supannCMSType - Card type'),
        'supannCMSType_type_'.$ldapName, TRUE,
        $types, '', $typeLabels
      ),
      new SelectAttribute(
        _('Source'), _('Card management system and establishment'),
        'supannCMSSource_source_'.$ldapName, TRUE,
        $supannCMSSources
      ),
      new SelectAttribute(
        _('Domain'), _('Application domain'),
        'none_domaine_'.$ldapName, TRUE,
        array_keys($this->getConfigAppDomains())
      ),
      new StringAttribute(
        _('Id'), _('Application id'),
        'none_id_'.$ldapName, TRUE
      ),
      new BooleanAttribute(
        _('Valid'), _('Application validity'),
        'none_valide_'.$ldapName, TRUE,
        TRUE, '',
        'vrai', 'faux'
      ),
      new GeneralizedTimeDateAttribute(
        _('End date'), _('End of validity date, if any'),
        'supannCMSDateFin_datefin_'.$ldapName, FALSE,
        ''
      ),
    ];
    parent::__construct($description, $ldapName, $attributes, $acl, $label);
  }

  protected function isValid (): bool
  {
    return ($this->attributes[4]->getValue() === TRUE);
  }

  protected function getConfigAppDomains (): array
  {
    // CMS AppDomain
    $result = supann::getSupannObjects(
      'fdSupannCMSRDN',
      'fdSupannObjectCMSAppDomain',
      'supannObjectCMSAppDomain'
    );

    // Get only the option and domain from the key
    $appDomains = [];
    foreach (array_keys($result) as $optionDomain) {
      list($option, $domain) = explode(':', $optionDomain);
      $appDomains[$domain] = $option;
    }
    return $appDomains;
  }

  function supannGetValues (&$values)
  {
    foreach ($this->attributes as &$attribute) {
      list($attrname, ) = explode('_', $attribute->getLdapName());
      if ($attrname == 'none') {
        continue;
      }
      if (!isset($values[$attrname])) {
        $values[$attrname] = [];
      }
      if (!$this->isTemplate()) {
        $value = $attribute->getValue();
        if ($value == '') {
          continue;
        }
        if ($this->isValid()) {
          $values[$attrname][$value] = $value;
        }
      }
    }
    unset($attribute);
    if ($this->isValid() && !$this->isTemplate()) {
      $domains  = $this->getConfigAppDomains();
      $domain   = $this->attributes[2]->getValue();
      $id       = $this->attributes[3]->getValue();
      $supannCMSAppIdDomaine  = $id.'@'.$domain;
      $supannCMSAppId         = $domains[$domain].';'.$id;
      $values['supannCMSAppIdDomaine'][$supannCMSAppIdDomaine] = $supannCMSAppIdDomaine;
      $values['supannCMSAppId'][$supannCMSAppId] = $supannCMSAppId;
    } else {
      if (!isset($values['supannCMSAppIdDomaine'])) {
        $values['supannCMSAppIdDomaine'] = [];
      }
      if (!isset($values['supannCMSAppId'])) {
        $values['supannCMSAppId'] = [];
      }
    }
  }
}
