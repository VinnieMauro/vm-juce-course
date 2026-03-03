#pragma once

namespace tremolo {
class Tremolo {
public:
  //Tipi di forma d'onda di LFO: creiamo una classe enum che li raccoglie (la variabile currentLfo permette di sapere quale forma d'onda stiamo usando, la instanziamo come membro private della classe)
  enum class LfoWaveform {
    sine,
  };

  //Costruttore:
  Tremolo() {
    lfo.setFrequency(5.f, true);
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

    //Prepariamo l'oscillatore con il processSpec
    lfo.prepare(processSpec);

  }

  void process(juce::AudioBuffer<float>& buffer) noexcept {
    // for each frame
    for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples())) {

      //Calcola il valore dell'LFO per questo frame
      const auto lfoValue = lfo.processSample(0.f);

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
    //Reset di lfo
    lfo.reset();
  }

private:
  // You should put class members and private functions here
  juce::dsp::Oscillator<float> lfo {[](auto phase){return std::sin(phase);}};

  //Variabile che indica l'attuale forma d'onda dell'LFO; l'enum LfoWaveform è definito in public
  LfoWaveform currentLfo = LfoWaveform::sine;
};
}  // namespace tremolo
