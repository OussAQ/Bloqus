/****************************************************************************
** Meta object code from reading C++ file 'bloqus_gui_game_scene.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../src/bloqus_gui_game_scene.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'bloqus_gui_game_scene.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Bloqus__Gui__Game_Scene_t {
    QByteArrayData data[11];
    char stringdata0[175];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Bloqus__Gui__Game_Scene_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Bloqus__Gui__Game_Scene_t qt_meta_stringdata_Bloqus__Gui__Game_Scene = {
    {
QT_MOC_LITERAL(0, 0, 23), // "Bloqus::Gui::Game_Scene"
QT_MOC_LITERAL(1, 24, 8), // "gameEnds"
QT_MOC_LITERAL(2, 33, 0), // ""
QT_MOC_LITERAL(3, 34, 18), // "playerMoveRejected"
QT_MOC_LITERAL(4, 53, 33), // "const::Bloqus::Game::Player_M..."
QT_MOC_LITERAL(5, 87, 2), // "pm"
QT_MOC_LITERAL(6, 90, 18), // "playerMoveAccepted"
QT_MOC_LITERAL(7, 109, 14), // "playerCantPlay"
QT_MOC_LITERAL(8, 124, 25), // "::Bloqus::Game::Player_Id"
QT_MOC_LITERAL(9, 150, 3), // "pid"
QT_MOC_LITERAL(10, 154, 20) // "currentPlayerChanged"

    },
    "Bloqus::Gui::Game_Scene\0gameEnds\0\0"
    "playerMoveRejected\0const::Bloqus::Game::Player_Move&\0"
    "pm\0playerMoveAccepted\0playerCantPlay\0"
    "::Bloqus::Game::Player_Id\0pid\0"
    "currentPlayerChanged"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Bloqus__Gui__Game_Scene[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   39,    2, 0x09 /* Protected */,
       3,    1,   40,    2, 0x09 /* Protected */,
       6,    1,   43,    2, 0x09 /* Protected */,
       7,    1,   46,    2, 0x09 /* Protected */,
      10,    1,   49,    2, 0x09 /* Protected */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void, 0x80000000 | 4,    5,
    QMetaType::Void, 0x80000000 | 8,    9,
    QMetaType::Void, 0x80000000 | 8,    9,

       0        // eod
};

void Bloqus::Gui::Game_Scene::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Game_Scene *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->gameEnds(); break;
        case 1: _t->playerMoveRejected((*reinterpret_cast< const::Bloqus::Game::Player_Move(*)>(_a[1]))); break;
        case 2: _t->playerMoveAccepted((*reinterpret_cast< const::Bloqus::Game::Player_Move(*)>(_a[1]))); break;
        case 3: _t->playerCantPlay((*reinterpret_cast< ::Bloqus::Game::Player_Id(*)>(_a[1]))); break;
        case 4: _t->currentPlayerChanged((*reinterpret_cast< ::Bloqus::Game::Player_Id(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject Bloqus::Gui::Game_Scene::staticMetaObject = { {
    QMetaObject::SuperData::link<QGraphicsScene::staticMetaObject>(),
    qt_meta_stringdata_Bloqus__Gui__Game_Scene.data,
    qt_meta_data_Bloqus__Gui__Game_Scene,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Bloqus::Gui::Game_Scene::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Bloqus::Gui::Game_Scene::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Bloqus__Gui__Game_Scene.stringdata0))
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
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
