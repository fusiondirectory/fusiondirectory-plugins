<?php
/*
  This code is part of FusionDirectory (http://www.fusiondirectory.org/)

  Copyright (C) 2018-2019 FusionDirectory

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
  Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA 02110-1301, USA.
*/

class webauthnConfig extends multiPluginSection
{
  static function plInfo (): array
  {
    return [
      'plShortName'     => _('WebAuthn'),
      'plTitle'         => _('WebAuthn configuration'),
      'plDescription'   => _('FusionDirectory WebAuthn plugin configuration'),
      'plObjectClass'   => ['fdWebauthnPluginConf'],
      'plCategory'      => ['configuration'],
      'plObjectType'    => ['smallConfig'],

      'plProvidedAcls'  => parent::generatePlProvidedAcls(static::getAttributesInfo())
    ];
  }

  static function getAttributesInfo (): array
  {
    global $config;

    return [
      'webauthn' => [
        'name'  => _('WebAuthn'),
        'attrs' => [
          new SetAttribute(
            new SelectAttribute(
              _('Formats'), _('List of allowed formats'),
              'fdWebauthnFormats', FALSE,
              ['android-key','android-safetynet','fido-u2f','packed','none']
            ),
            ['android-key','fido-u2f','packed']
          ),
          new StringAttribute(
            _('Relying party ID'), _('Domain that new registrations are bound to. Leave empty to use the request host name.'),
            'fdWebauthnRpId', FALSE,
            ''
          ),
          /* The WebAuthn specification (section 14.6.1) forbids personally
           * identifying information in the user handle, because authenticators
           * may reveal the user handle without user verification. uid and mail
           * are therefore not offered. */
          new SelectAttribute(
            _('User handle'), _('User attribute stored in new registrations as the WebAuthn user handle.'),
            'fdWebauthnUserHandle', TRUE,
            ['dn', 'entryUUID'], 'dn'
          ),
          new BooleanAttribute(
            _('Resident key'), _('Require new registrations to be passkeys.'),
            'fdWebauthnResidentKey', FALSE,
            FALSE
          ),
          new SelectAttribute(
            _('User verification'), _('Whether the user must confirm each use of a credential with a PIN or a biometric.'),
            'fdWebauthnUserVerification', TRUE,
            ['preferred', 'required', 'discouraged'], 'preferred'
          ),
        ]
      ],
      'totp' => [
        'name'  => _('TOTP'),
        'attrs' => [
          new SelectAttribute(
            _('Digest'), _('Digest to use for TOTP tokens'),
            'fdTotpDigest', TRUE,
            hash_algos(), 'sha1'
          ),
          new IntAttribute(
            _('Period'), _('Validity period for TOTP tokens'),
            'fdTotpPeriod', TRUE,
            1, FALSE, 30
          ),
          new IntAttribute(
            _('Digits'), _('Number of digits for TOTP tokens'),
            'fdTotpDigits', TRUE,
            1, FALSE, 6
          ),
        ]
      ],
    ];
  }
}
