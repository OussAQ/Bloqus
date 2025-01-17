/****************************************************************************
** Meta object code from reading C++ file 'bloqus_game_computer_player.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../src/bloqus_game_computer_player.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'bloqus_game_computer_player.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Bloqus__Game__Computer_Player_t {
    QByteArrayData data[5];
    char stringdata0[60];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Bloqus__Game__Computer_Player_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Bloqus__Game__Computer_Player_t qt_meta_stringdata_Bloqus__Game__Computer_Player = {
    {
QT_MOC_LITERAL(0, 0, 29), // "Bloqus::Game::Computer_Player"
QT_MOC_LITERAL(1, 30, 10), // "setCurrent"
QT_MOC_LITERAL(2, 41, 0), // ""
QT_MOC_LITERAL(3, 42, 4), // "stop"
QT_MOC_LITERAL(4, 47, 12) // "thinkingDone"

    },
    "Bloqus::Game::Computer_Player\0setCurrent\0"
    "\0stop\0thinkingDone"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Bloqus__Game__Computer_Player[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   29,    2, 0x0a /* Public */,
       3,    0,   32,    2, 0x0a /* Public */,
       4,    0,   33,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void, QMetaType::Bool,    2,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void Bloqus::Game::Computer_Player::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<Computer_Player *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->setCurrent((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 1: _t->stop(); break;
        case 2: _t->thinkingDone(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject Bloqus::Game::Computer_Player::staticMetaObject = { {
    QMetaObject::SuperData::link<Player::staticMetaObject>(),
    qt_meta_stringdata_Bloqus__Game__Computer_Player.data,
    qt_meta_data_Bloqus__Game__Computer_Player,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Bloqus::Game::Computer_Player::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Bloqus::Game::Computer_Player::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Bloqus__Game__Computer_Player.stringdata0))
        return static_cast<void*>(this);
    return Player::qt_metacast(_clname);
}

int Bloqus::Game::Computer_Player::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Player::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 3;
    }
    return _id;
}
struct qt_meta_stringdata_Bloqus__Game__Thinking_Thread_t {
    QByteArrayData data[1];
    char stringdata0[30];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Bloqus__Game__Thinking_Thread_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Bloqus__Game__Thinking_Thread_t qt_meta_stringdata_Bloqus__Game__Thinking_Thread = {
    {
QT_MOC_LITERAL(0, 0, 29) // "Bloqus::Game::Thinking_Thread"

    },
    "Bloqus::Game::Thinking_Thread"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Bloqus__Game__Thinking_Thread[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

       0        // eod
};

void Bloqus::Game::Thinking_Thread::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

QT_INIT_METAOBJECT const QMetaObject Bloqus::Game::Thinking_Thread::staticMetaObject = { {
    QMetaObject::SuperData::link<QThread::staticMetaObject>(),
    qt_meta_stringdata_Bloqus__Game__Thinking_Thread.data,
    qt_meta_data_Bloqus__Game__Thinking_Thread,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Bloqus::Game::Thinking_Thread::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Bloqus::Game::Thinking_Thread::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Bloqus__Game__Thinking_Thread.stringdata0))
        return static_cast<void*>(this);
    return QThread::qt_metacast(_clname);
}

int Bloqus::Game::Thinking_Thread::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QThread::qt_metacall(_c, _id, _a);
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
