/****************************************************************************
** Meta object code from reading C++ file 'bloqus_game_game.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.8.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../include/game/bloqus_game_game.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'bloqus_game_game.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.8.1. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN6Bloqus4Game4GameE_t {};
} // unnamed namespace


#ifdef QT_MOC_HAS_STRINGDATA
static constexpr auto qt_meta_stringdata_ZN6Bloqus4Game4GameE = QtMocHelpers::stringData(
    "Bloqus::Game::Game",
    "gameEnds",
    "",
    "playerMoveRejected",
    "::Bloqus::Game::Player_Move",
    "pm",
    "playerMoveAccepted",
    "playerCantPlay",
    "::Bloqus::Game::Player_Id",
    "pid",
    "currentPlayerChanged",
    "gameStopped",
    "startGame",
    "stopGame"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA

Q_CONSTINIT static const uint qt_meta_data_ZN6Bloqus4Game4GameE[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   62,    2, 0x06,    1 /* Public */,
       3,    1,   63,    2, 0x06,    2 /* Public */,
       6,    1,   66,    2, 0x06,    4 /* Public */,
       7,    1,   69,    2, 0x106,    6 /* Public | MethodIsConst  */,
      10,    1,   72,    2, 0x06,    8 /* Public */,
      11,    0,   75,    2, 0x06,   10 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      12,    0,   76,    2, 0x0a,   11 /* Public */,
      13,    0,   77,    2, 0x0a,   12 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void, 0x80000000 | 8,    9,
    QMetaType::Void, 0x80000000 | 8,    9,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject Bloqus::Game::Game::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_ZN6Bloqus4Game4GameE.offsetsAndSizes,
    qt_meta_data_ZN6Bloqus4Game4GameE,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_tag_ZN6Bloqus4Game4GameE_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Game, std::true_type>,
        // method 'gameEnds'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'playerMoveRejected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const ::Bloqus::Game::Player_Move &, std::false_type>,
        // method 'playerMoveAccepted'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const ::Bloqus::Game::Player_Move &, std::false_type>,
        // method 'playerCantPlay'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<::Bloqus::Game::Player_Id, std::false_type>,
        // method 'currentPlayerChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<::Bloqus::Game::Player_Id, std::false_type>,
        // method 'gameStopped'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'startGame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'stopGame'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void Bloqus::Game::Game::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Game *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->gameEnds(); break;
        case 1: _t->playerMoveRejected((*reinterpret_cast< std::add_pointer_t<::Bloqus::Game::Player_Move>>(_a[1]))); break;
        case 2: _t->playerMoveAccepted((*reinterpret_cast< std::add_pointer_t<::Bloqus::Game::Player_Move>>(_a[1]))); break;
        case 3: _t->playerCantPlay((*reinterpret_cast< std::add_pointer_t<::Bloqus::Game::Player_Id>>(_a[1]))); break;
        case 4: _t->currentPlayerChanged((*reinterpret_cast< std::add_pointer_t<::Bloqus::Game::Player_Id>>(_a[1]))); break;
        case 5: _t->gameStopped(); break;
        case 6: _t->startGame(); break;
        case 7: _t->stopGame(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _q_method_type = void (Game::*)();
            if (_q_method_type _q_method = &Game::gameEnds; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _q_method_type = void (Game::*)(const ::Bloqus::Game::Player_Move & );
            if (_q_method_type _q_method = &Game::playerMoveRejected; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _q_method_type = void (Game::*)(const ::Bloqus::Game::Player_Move & );
            if (_q_method_type _q_method = &Game::playerMoveAccepted; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _q_method_type = void (Game::*)(::Bloqus::Game::Player_Id ) const;
            if (_q_method_type _q_method = &Game::playerCantPlay; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _q_method_type = void (Game::*)(::Bloqus::Game::Player_Id );
            if (_q_method_type _q_method = &Game::currentPlayerChanged; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _q_method_type = void (Game::*)();
            if (_q_method_type _q_method = &Game::gameStopped; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
    }
}

const QMetaObject *Bloqus::Game::Game::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Bloqus::Game::Game::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ZN6Bloqus4Game4GameE.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Bloqus::Game::Game::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void Bloqus::Game::Game::gameEnds()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Bloqus::Game::Game::playerMoveRejected(const ::Bloqus::Game::Player_Move & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Bloqus::Game::Game::playerMoveAccepted(const ::Bloqus::Game::Player_Move & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void Bloqus::Game::Game::playerCantPlay(::Bloqus::Game::Player_Id _t1)const
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(const_cast< Bloqus::Game::Game *>(this), &staticMetaObject, 3, _a);
}

// SIGNAL 4
void Bloqus::Game::Game::currentPlayerChanged(::Bloqus::Game::Player_Id _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void Bloqus::Game::Game::gameStopped()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}
QT_WARNING_POP
