#pragma once

namespace tremolo {
class Tremolo {
public:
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

      // TODO: calculate the modulation value

      // for each channel sample in the frame
      for (const auto channelIndex :
           std::views::iota(0, buffer.getNumChannels())) {
        // get the input sample
        const auto inputSample = buffer.getSample(channelIndex, frameIndex);

        //TEST: assegnamo direttamente all'output il valore del'LFO e lo scaliamo per evitare di avere un volume troppo alto
        const auto outputSample = 0.1f * lfoValue;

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
};
}  // namespace tremolo
