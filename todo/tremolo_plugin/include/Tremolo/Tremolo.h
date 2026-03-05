#pragma once

namespace tremolo {
class Tremolo {
public:
  //Tipi di forma d'onda di LFO: creiamo una classe enum che li raccoglie (la variabile currentLfo permette di sapere quale forma d'onda stiamo usando, la instanziamo come membro private della classe)
  //N.B.: Specifichiamo che il tipo sottostante dell'enum è size_t, così possiamo usarlo come indice per accedere agli LFO nell'array (e possiamo usare toUnderlyingType per convertire l'enum in un intero)
  enum class LfoWaveform : size_t {
    sine = 0,
  };

  //Costruttore:
  Tremolo() {

    //Imposta frequenza per ogni lfo
    for (auto& lfo : lfos) {
      lfo.setFrequency(5.f, true);
    }
  }

  void prepare(double sampleRate, int expectedMaxFramesPerBlock) {
    /*Questo possiamo toglierlo perché impostiamo numChannels di processBlock a 1, quindi non c'è il rischio di avere canali in più da pulire
      juce::ignoreUnused(sampleRate, expectedMaxFramesPerBlock);
    */

    //Dobbiamo assegnare a processSpec i valori di sampleRate, expectedMaxFramesPerBlock e numChannels (che è 1 in questo caso)
    const juce::dsp::ProcessSpec processSpec{
      .sampleRate = sampleRate,
      .maximumBlockSize = static_cast<juce::uint32>(expectedMaxFramesPerBlock),
      .numChannels = 1u,
    };

    //Prepariamo ciascun lfo dell'array con il processSpec
    for (auto& lfo : lfos) {
      lfo.prepare(processSpec);
    }

  }

  void process(juce::AudioBuffer<float>& buffer) noexcept {
    // for each frame
    for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples())) {

      //Calcola il valore dell'LFO per questo frame usando la funzione getNextLfoValue, che restituisce il valore dell'LFO selezionato (quindi quello indicato da currentLfo)
      const auto lfoValue = getNextLfoValue();

      //Depth della modulazione (valore noto, dunque usiamo constexpr per calcolarlo a compile time)
      constexpr auto modulationDepth = 0.4f;

      //Calcolo del valore della modulazione (necessario calcolarlo a runtime perché dipende dal valore dell'LFO)
      const auto modulationValue = modulationDepth * ((lfoValue + 1.f) * 0.5f);

      // for each channel sample in the frame
      for (const auto channelIndex :
           std::views::iota(0, buffer.getNumChannels())) {
        // get the input sample
        const auto inputSample = buffer.getSample(channelIndex, frameIndex);

        //Moduliamo ogni sample del frame (quindi uno per canale del buffer) moltiplicandolo per il valore della modulazione
        const auto outputSample = inputSample * modulationValue;;

        // set the output sample
        buffer.setSample(channelIndex, frameIndex, outputSample);
      }
    }
  }

  void reset() noexcept {

    //Reset di ciascun lfo dell'array
    for (auto& lfo : lfos) {
      lfo.reset();
    }

  }

private:
  // You should put class members and private functions here

  //Funzione che restituisce il valore dell'LFO selezionato (quindi quello indicato da currentLfo); usiamo toUnderlyingType per convertire l'enum in un intero che rappresenta l'indice dell'LFO nell'array
  float getNextLfoValue() {
    return lfos[juce::toUnderlyingType(currentLfo)].processSample(0.f);
  }
  //Array di Oscillator che rappresentano i vari lfo con le varie forme d'onda
  std::array<juce::dsp::Oscillator<float>, 1> lfos {juce::dsp::Oscillator<float> {[] (auto phase) { return std::sin(phase); }}};

  //Variabile che indica l'attuale forma d'onda dell'LFO; l'enum LfoWaveform è definito in public
  LfoWaveform currentLfo = LfoWaveform::sine;
};
}  // namespace tremolo
