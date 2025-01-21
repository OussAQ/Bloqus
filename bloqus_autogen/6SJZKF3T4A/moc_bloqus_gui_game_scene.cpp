/****************************************************************************
** Meta object code from reading C++ file 'bloqus_gui_game_scene.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.8.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../include/game/bloqus_gui_game_scene.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'bloqus_gui_game_scene.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN6Bloqus3Gui10Game_SceneE_t {};
} // unnamed namespace


#ifdef QT_MOC_HAS_STRINGDATA
static constexpr auto qt_meta_stringdata_ZN6Bloqus3Gui10Game_SceneE = QtMocHelpers::stringData(
    "Bloqus::Gui::Game_Scene",
    "gameEnds",
    "",
    "playerMoveRejected",
    "::Bloqus::Game::Player_Move",
    "pm",
    "playerMoveAccepted",
    "playerCantPlay",
    "::Bloqus::Game::Player_Id",
    "pid",
    "currentPlayerChanged"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA

Q_CONSTINIT static const uint qt_meta_data_ZN6Bloqus3Gui10Game_SceneE[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   44,    2, 0x09,    1 /* Protected */,
       3,    1,   45,    2, 0x09,    2 /* Protected */,
       6,    1,   48,    2, 0x09,    4 /* Protected */,
       7,    1,   51,    2, 0x09,    6 /* Protected */,
      10,    1,   54,    2, 0x09,    8 /* Protected */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void, 0x80000000 | 8,    9,
    QMetaType::Void, 0x80000000 | 8,    9,

       0        // eod
};

Q_CONSTINIT const QMetaObject Bloqus::Gui::Game_Scene::staticMetaObject = { {
    QMetaObject::SuperData::link<QGraphicsScene::staticMetaObject>(),
    qt_meta_stringdata_ZN6Bloqus3Gui10Game_SceneE.offsetsAndSizes,
    qt_meta_data_ZN6Bloqus3Gui10Game_SceneE,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_tag_ZN6Bloqus3Gui10Game_SceneE_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<Game_Scene, std::true_type>,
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
        QtPrivate::TypeAndForceComplete<::Bloqus::Game::Player_Id, std::false_type>
    >,
    nullptr
} };

void Bloqus::Gui::Game_Scene::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Game_Scene *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->gameEnds(); break;
        case 1: _t->playerMoveRejected((*reinterpret_cast< std::add_pointer_t<::Bloqus::Game::Player_Move>>(_a[1]))); break;
        case 2: _t->playerMoveAccepted((*reinterpret_cast< std::add_pointer_t<::Bloqus::Game::Player_Move>>(_a[1]))); break;
        case 3: _t->playerCantPlay((*reinterpret_cast< std::add_pointer_t<::Bloqus::Game::Player_Id>>(_a[1]))); break;
        case 4: _t->currentPlayerChanged((*reinterpret_cast< std::add_pointer_t<::Bloqus::Game::Player_Id>>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObject *Bloqus::Gui::Game_Scene::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Bloqus::Gui::Game_Scene::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ZN6Bloqus3Gui10Game_SceneE.stringdata0))
        return static_cast<void*>(this);
    return QGraphicsScene::qt_metacast(_clname);
}

int Bloqus::Gui::Game_Scene::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QGraphicsScene::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }
    return _id;
}
QT_WARNING_POP
