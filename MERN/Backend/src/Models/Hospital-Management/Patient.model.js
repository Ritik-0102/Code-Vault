import mongoose from "mongoose"

const PatientSchema = new mongoose.Schema(
  {
    name: {
        type: String,
        required: true
    },
    age: {
        type: Number,
        required: true
    },  
    gender: {
        type: String,
        required: true
    },
    address: {
        type: String,
        required: true
    },
    diagnosedWith: {
        type: String,
        required: true,
    },
    admittedIn: {
        type: mongoose.Schema.Types.ObjectId,
        ref: "Hospital",
        required: true
    },
    admittedUnder: {
        type: mongoose.Schema.Types.ObjectId,
        ref: "Doctor",
        required: true
    }
}, { timestamps: true })

export default mongoose.model("Patient", PatientSchema)