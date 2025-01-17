/****************************************************************************
** Meta object code from reading C++ file 'bloqus_game_game.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../src/bloqus_game_game.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'bloqus_game_game.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Bloqus__Game__Game_t {
    QByteArrayData data[14];
    char stringdata0[201];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Bloqus__Game__Game_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Bloqus__Game__Game_t qt_meta_stringdata_Bloqus__Game__Game = {
    {
QT_MOC_LITERAL(0, 0, 18), // "Bloqus::Game::Game"
QT_MOC_LITERAL(1, 19, 8), // "gameEnds"
QT_MOC_LITERAL(2, 28, 0), // ""
QT_MOC_LITERAL(3, 29, 18), // "playerMoveRejected"
QT_MOC_LITERAL(4, 48, 33), // "const::Bloqus::Game::Player_M..."
QT_MOC_LITERAL(5, 82, 2), // "pm"
QT_MOC_LITERAL(6, 85, 18), // "playerMoveAccepted"
QT_MOC_LITERAL(7, 104, 14), // "playerCantPlay"
QT_MOC_LITERAL(8, 119, 25), // "::Bloqus::Game::Player_Id"
QT_MOC_LITERAL(9, 145, 3), // "pid"
QT_MOC_LITERAL(10, 149, 20), // "currentPlayerChanged"
QT_MOC_LITERAL(11, 170, 11), // "gameStopped"
QT_MOC_LITERAL(12, 182, 9), // "startGame"
QT_MOC_LITERAL(13, 192, 8) // "stopGame"

    },
    "Bloqus::Game::Game\0gameEnds\0\0"
    "playerMoveRejected\0const::Bloqus::Game::Player_Move&\0"
    "pm\0playerMoveAccepted\0playerCantPlay\0"
    "::Bloqus::Game::Player_Id\0pid\0"
    "currentPlayerChanged\0gameStopped\0"
    "startGame\0stopGame"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Bloqus__Game__Game[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   54,    2, 0x06 /* Public */,
       3,    1,   55,    2, 0x06 /* Public */,
       6,    1,   58,    2, 0x06 /* Public */,
       7,    1,   61,    2, 0x06 /* Public */,
      10,    1,   64,    2, 0x06 /* Public */,
      11,    0,   67,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      12,    0,   68,    2, 0x0a /* Public */,
      13,    0,   69,    2, 0x0a /* Public */,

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

void Bloqus::Game::Game::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Game *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->gameEnds(); break;
        case 1: _t->playerMoveRejected((*reinterpret_cast< const::Bloqus::Game::Player_Move(*)>(_a[1]))); break;
        case 2: _t->playerMoveAccepted((*reinterpret_cast< const::Bloqus::Game::Player_Move(*)>(_a[1]))); break;
        case 3: _t->playerCantPlay((*reinterpret_cast< ::Bloqus::Game::Player_Id(*)>(_a[1]))); break;
        case 4: _t->currentPlayerChanged((*reinterpret_cast< ::Bloqus::Game::Player_Id(*)>(_a[1]))); break;
        case 5: _t->gameStopped(); break;
        case 6: _t->startGame(); break;
        case 7: _t->stopGame(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (Game::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Game::gameEnds)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (Game::*)(const ::Bloqus::Game::Player_Move & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Game::playerMoveRejected)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (Game::*)(const ::Bloqus::Game::Player_Move & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Game::playerMoveAccepted)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (Game::*)(::Bloqus::Game::Player_Id ) const;
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Game::playerCantPlay)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (Game::*)(::Bloqus::Game::Player_Id );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Game::currentPlayerChanged)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (Game::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Game::gameStopped)) {
                *result = 5;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject Bloqus::Game::Game::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_Bloqus__Game__Game.data,
    qt_meta_data_Bloqus__Game__Game,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Bloqus::Game::Game::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Bloqus::Game::Game::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Bloqus__Game__Game.stringdata0))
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
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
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
QT_END_MOC_NAMESPACE
