import mongoose from "mongoose"

const medicalRecordSchema = new mongoose.Schema(
  {
    patientId: {
        type: mongoose.Schema.Types.ObjectId,
        ref: "Patient",
        required: true
    },
    diagnosis: {
        type: String,
        required: true
    },
    treatment: {
        type: String,
        required: true
    },
    date: {
        type: Date,
        required: true
    }
}, { timestamps: true })

export default mongoose.model("MedicalRecord", medicalRecordSchema)