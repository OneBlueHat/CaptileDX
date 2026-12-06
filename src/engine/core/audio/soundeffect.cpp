/* AUDIOPLAYER (Source) - Ethan Jones - audioplayer
 * DESCRIPTION:
 *
 */

/*======== HEADERS ==========================================================*/
#include <string>
#include <vector>

#include "sound.hpp"

/*===========================================================================*/

/*======== SOUNDEFFECT: CONSTRUCTOR =========================================*/
SoundEffect::SoundEffect(
    std::string name,
    ma_engine* engine,
    const std::string& filePath,
    std::size_t poolSize)
    : _name(std::move(name)) {

    /*-------- VALIDATE INPUTS ----------------------------------------------*/
    if (!engine || poolSize == 0) {
        return;
    }
    /*-----------------------------------------------------------------------*/

    _pool.reserve(poolSize);

    /*-------- LOAD THE ORIGINAL INSTANCE -----------------------------------*/
    SoundResource primary(engine, filePath.c_str());
    if (!primary.isValid()) {
        return;
    }
    /*-----------------------------------------------------------------------*/

    /*-------- CLONE THE REST OF THE INSTANCES ------------------------------*/
    _pool.push_back(std::move(primary));
    for (std::size_t i = 1; i < poolSize; ++i) {
        SoundResource clone = SoundResource::cloneFrom(engine, _pool.front());
        if (clone.isValid()) {
            _pool.push_back(std::move(clone));
        }
    }
    /*-----------------------------------------------------------------------*/
}
/*===========================================================================*/

/*======== SOUNDEFFECT: PLAY FROM START =====================================*/
bool SoundEffect::playFromStart(ma_engine* engine){
    for(int i = 0; i < _pool.size(); i++){
        if(_pool[i].isFinished()){
            _pool[i].playFromStart();
            return true;
        }
    }
    return false;
}
/*===========================================================================*/

/*======== SOUNDEFFECT: STOP ALL SOUNDS =====================================*/
void SoundEffect::stopAll(){
    for(int i = 0; i < _pool.size(); i++){
        _pool[i].stop();
    }
}
/*===========================================================================*/

/*======== SOUNDEFFECT: RETURN NAME =========================================*/
const std::string& SoundEffect::name() const {
    return _name;
}
/*===========================================================================*/

/*======== SOUNDEFFECT: COMPARISON OPERATORS ================================*/
bool SoundEffect::operator==(SoundEffect& that) const {
    return _name == that._name;
}

bool SoundEffect::operator!=(SoundEffect& that) const {
    return _name != that._name;
}

bool SoundEffect::operator>(SoundEffect& that) const {
    return _name > that._name;
}

bool SoundEffect::operator<(SoundEffect& that) const {
    return _name < that._name;
}

bool SoundEffect::operator<=(SoundEffect& that) const {
    return _name <= that._name;
}

bool SoundEffect::operator>=(SoundEffect& that) const {
    return _name >= that._name;
}
/*===========================================================================*/
